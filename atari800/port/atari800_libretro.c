/*
 * atari800_libretro.c - Rombie's libretro port of Atari800 (the Atari 5200 and the 8-bit computers)
 *
 * Copyright (C) 2026 Bro Code Technologies
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * Written for Rombie from two sources only: the libretro API (libretro.h, MIT, from the pinned RetroArch)
 * and Atari800's own GPL-2.0-or-later sources, chiefly its headless library (src/libatari800/), which
 * this port drives a frame at a time, and its SDL frontend (src/sdl/input.c) for which PC keys play the
 * Atari's own (F2-F7, Home, Caps Lock, the backquote). It replaces libretro-atari800's libretro/ folder,
 * none of which it was written from or compiles. It also takes the place of src/libatari800/input.c:
 * PLATFORM_Keyboard, PLATFORM_PORT and PLATFORM_TRIG read the state below instead of an input array.
 */

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "libretro.h"

#include "config.h"
#include "atari.h"
#include "akey.h"
#include "input.h"
#include "colours.h"
#include "screen.h"
#include "sound.h"
#include "platform.h"
#include "cartridge.h"
#include "cartridge_info.h"
#include "libatari800/libatari800.h"
#include "libatari800/input.h"

#define OUT_X 24
#define OUT_WIDTH 336
#define OUT_HEIGHT 240
#define SAMPLE_RATE 44100
#define HOLD_FRAMES 2
#define ANALOG_DEAD_ZONE 0x2000

static retro_environment_t environ_cb;
static retro_video_refresh_t video_cb;
static retro_audio_sample_t audio_cb;
static retro_audio_sample_batch_t audio_batch_cb;
static retro_input_poll_t input_poll_cb;
static retro_input_state_t input_state_cb;
static retro_log_printf_t log_cb;

static uint32_t frame_buf[OUT_WIDTH * OUT_HEIGHT];
static int16_t audio_buf[2 * 2048];
static emulator_state_t state_buf;
static input_template_t input_array;

static int is_5200;
static int running;

/* The state PLATFORM_Keyboard, PLATFORM_PORT and PLATFORM_TRIG hand Atari800 for the frame being run. */
static int frame_key = AKEY_NONE;
static int frame_shift;
static int frame_consol = INPUT_CONSOL_NONE;
static int frame_port[2] = {0xff, 0xff};
static int frame_trig[4] = {1, 1, 1, 1};

/* The keyboard, as the frontend's keyboard callback reports it. A key is held for at least HOLD_FRAMES
   frames, so a press and release between two frames still reaches the Atari. */
static int held_akey = AKEY_NONE;
static unsigned held_keycode;
static int held_frames;
static int held_released = 1;
static int kb_lshift, kb_rshift, kb_lctrl;
/* Option, Select, Start (F2, F3, F4): held, and frames left of their shortest press. */
static int consol_down[3];
static int consol_frames[3];
static int pending_reset; /* AKEY_WARMSTART or AKEY_COLDSTART, from F5 */

static void fallback_log(enum retro_log_level level, const char *fmt, ...)
{
	va_list ap;
	(void)level;
	va_start(ap, fmt);
	vfprintf(stderr, fmt, ap);
	va_end(ap);
}

static int file_exists(const char *path)
{
	struct stat st;
	return stat(path, &st) == 0 && S_ISREG(st.st_mode);
}

static long file_size(const char *path)
{
	struct stat st;
	return stat(path, &st) == 0 ? (long)st.st_size : -1;
}

static int has_cart_header(const char *path)
{
	unsigned char head[4];
	int ok = 0;
	FILE *fp = fopen(path, "rb");
	if (fp != NULL) {
		ok = fread(head, 1, 4, fp) == 4 && memcmp(head, "CART", 4) == 0;
		fclose(fp);
	}
	return ok;
}

static const char *extension(const char *path)
{
	const char *dot = strrchr(path, '.');
	const char *slash = strrchr(path, '/');
	if (dot == NULL || (slash != NULL && dot < slash))
		return "";
	return dot + 1;
}

static int ext_is(const char *ext, const char *want)
{
	while (*ext && *want) {
		char a = *ext++, b = *want++;
		if (a >= 'A' && a <= 'Z')
			a += 'a' - 'A';
		if (a != b)
			return 0;
	}
	return *ext == '\0' && *want == '\0';
}

/* A raw cartridge's type from its size, since a raw dump carries none: Atari800's CARTRIDGE_* numbers
   (cartridge_info.h). A 16 KB 5200 cartridge may be either kind; most are two-chip. */
static int raw_cart_type(long size, int for_5200)
{
	if (size <= 0 || size % 1024 != 0)
		return -1;
	switch (size / 1024) {
	case 4:   return for_5200 ? CARTRIDGE_5200_4 : -1;
	case 8:   return for_5200 ? CARTRIDGE_5200_8 : CARTRIDGE_STD_8;
	case 16:  return for_5200 ? CARTRIDGE_5200_EE_16 : CARTRIDGE_STD_16;
	case 32:  return for_5200 ? CARTRIDGE_5200_32 : -1;
	case 40:  return for_5200 ? CARTRIDGE_5200_40 : -1;
	case 64:  return for_5200 ? CARTRIDGE_5200_SUPER_64 : -1;
	case 128: return for_5200 ? CARTRIDGE_5200_SUPER_128 : -1;
	case 256: return for_5200 ? CARTRIDGE_5200_SUPER_256 : -1;
	case 512: return for_5200 ? CARTRIDGE_5200_SUPER_512 : -1;
	default:  return -1;
	}
}

static const char *option_value(const char *key, const char *fallback)
{
	struct retro_variable var;
	var.key = key;
	var.value = NULL;
	if (environ_cb(RETRO_ENVIRONMENT_GET_VARIABLE, &var) && var.value != NULL)
		return var.value;
	return fallback;
}

/* ------------------------------------------------------------------ keyboard */

static int char_to_akey(uint32_t c)
{
	if (c >= 'a' && c <= 'z') {
		static const int letters[26] = {
			AKEY_a, AKEY_b, AKEY_c, AKEY_d, AKEY_e, AKEY_f, AKEY_g, AKEY_h, AKEY_i, AKEY_j, AKEY_k, AKEY_l, AKEY_m,
			AKEY_n, AKEY_o, AKEY_p, AKEY_q, AKEY_r, AKEY_s, AKEY_t, AKEY_u, AKEY_v, AKEY_w, AKEY_x, AKEY_y, AKEY_z
		};
		return letters[c - 'a'];
	}
	if (c >= 'A' && c <= 'Z')
		return char_to_akey(c - 'A' + 'a') | AKEY_SHFT;
	switch (c) {
	case '0': return AKEY_0;
	case '1': return AKEY_1;
	case '2': return AKEY_2;
	case '3': return AKEY_3;
	case '4': return AKEY_4;
	case '5': return AKEY_5;
	case '6': return AKEY_6;
	case '7': return AKEY_7;
	case '8': return AKEY_8;
	case '9': return AKEY_9;
	case ' ': return AKEY_SPACE;
	case '!': return AKEY_EXCLAMATION;
	case '"': return AKEY_DBLQUOTE;
	case '#': return AKEY_HASH;
	case '$': return AKEY_DOLLAR;
	case '%': return AKEY_PERCENT;
	case '&': return AKEY_AMPERSAND;
	case '\'': return AKEY_QUOTE;
	case '(': return AKEY_PARENLEFT;
	case ')': return AKEY_PARENRIGHT;
	case '*': return AKEY_ASTERISK;
	case '+': return AKEY_PLUS;
	case ',': return AKEY_COMMA;
	case '-': return AKEY_MINUS;
	case '.': return AKEY_FULLSTOP;
	case '/': return AKEY_SLASH;
	case ':': return AKEY_COLON;
	case ';': return AKEY_SEMICOLON;
	case '<': return AKEY_LESS;
	case '=': return AKEY_EQUAL;
	case '>': return AKEY_GREATER;
	case '?': return AKEY_QUESTION;
	case '@': return AKEY_AT;
	case '[': return AKEY_BRACKETLEFT;
	case '\\': return AKEY_BACKSLASH;
	case ']': return AKEY_BRACKETRIGHT;
	case '^': return AKEY_CIRCUMFLEX;
	case '_': return AKEY_UNDERSCORE;
	case '|': return AKEY_BAR;
	case '`':
	case '~': return AKEY_ATARI;
	default: return AKEY_NONE;
	}
}

/* The 5200 keypad: the number row (and the numeric keypad), * on Minus and # on Equals. */
static int keypad_5200(unsigned keycode)
{
	switch (keycode) {
	case RETROK_0: case RETROK_KP0: return AKEY_5200_0;
	case RETROK_1: case RETROK_KP1: return AKEY_5200_1;
	case RETROK_2: case RETROK_KP2: return AKEY_5200_2;
	case RETROK_3: case RETROK_KP3: return AKEY_5200_3;
	case RETROK_4: case RETROK_KP4: return AKEY_5200_4;
	case RETROK_5: case RETROK_KP5: return AKEY_5200_5;
	case RETROK_6: case RETROK_KP6: return AKEY_5200_6;
	case RETROK_7: case RETROK_KP7: return AKEY_5200_7;
	case RETROK_8: case RETROK_KP8: return AKEY_5200_8;
	case RETROK_9: case RETROK_KP9: return AKEY_5200_9;
	case RETROK_MINUS: case RETROK_KP_MULTIPLY: return AKEY_5200_ASTERISK;
	case RETROK_EQUALS: return AKEY_5200_HASH;
	default: return AKEY_NONE;
	}
}

/* The computer's keys that type no character. */
static int special_key(unsigned keycode, int shift, int ctrl)
{
	switch (keycode) {
	case RETROK_RETURN:
	case RETROK_KP_ENTER: return AKEY_RETURN;
	case RETROK_BACKSPACE: return shift ? AKEY_DELETE_LINE : AKEY_BACKSPACE;
	case RETROK_DELETE: return shift ? AKEY_DELETE_LINE : AKEY_DELETE_CHAR;
	case RETROK_INSERT: return shift ? AKEY_INSERT_LINE : AKEY_INSERT_CHAR;
	case RETROK_ESCAPE: return AKEY_ESCAPE;
	case RETROK_TAB: return ctrl ? AKEY_CLRTAB : shift ? AKEY_SETTAB : AKEY_TAB;
	case RETROK_HOME: return AKEY_CLEAR;
	case RETROK_CAPSLOCK: return AKEY_CAPSTOGGLE;
	case RETROK_F6: return AKEY_HELP;
	case RETROK_F7: return AKEY_BREAK;
	default: return AKEY_NONE;
	}
}

static void press_key(int akey, unsigned keycode)
{
	held_akey = akey;
	held_keycode = keycode;
	held_frames = HOLD_FRAMES;
	/* A character with no key (keycode 0) never sees its key go up: it lets go after its shortest press. */
	held_released = keycode == RETROK_UNKNOWN;
}

static void RETRO_CALLCONV keyboard_cb(bool down, unsigned keycode, uint32_t character, uint16_t key_modifiers)
{
	int akey = AKEY_NONE;
	int shift, ctrl;
	(void)key_modifiers;

	switch (keycode) {
	case RETROK_LSHIFT: kb_lshift = down; return;
	case RETROK_RSHIFT: kb_rshift = down; return;
	/* Right Ctrl and the arrows are the joystick's in Rombie, so they type nothing. */
	case RETROK_LCTRL: kb_lctrl = down; return;
	case RETROK_RCTRL:
	case RETROK_UP: case RETROK_DOWN: case RETROK_LEFT: case RETROK_RIGHT:
	case RETROK_LALT: case RETROK_RALT: case RETROK_LSUPER: case RETROK_RSUPER:
		return;
	default:
		break;
	}

	if (!down) {
		if (keycode != RETROK_UNKNOWN && keycode == held_keycode)
			held_released = 1;
		if (!is_5200) {
			if (keycode == RETROK_F2) consol_down[0] = 0;
			if (keycode == RETROK_F3) consol_down[1] = 0;
			if (keycode == RETROK_F4) consol_down[2] = 0;
		}
		return;
	}

	if (is_5200) {
		akey = keypad_5200(keycode);
		if (akey != AKEY_NONE)
			press_key(akey, keycode);
		return;
	}

	shift = kb_lshift || kb_rshift;
	ctrl = kb_lctrl;
	switch (keycode) {
	case RETROK_F2: consol_down[0] = 1; consol_frames[0] = HOLD_FRAMES; return;
	case RETROK_F3: consol_down[1] = 1; consol_frames[1] = HOLD_FRAMES; return;
	case RETROK_F4: consol_down[2] = 1; consol_frames[2] = HOLD_FRAMES; return;
	case RETROK_F5: pending_reset = shift ? AKEY_COLDSTART : AKEY_WARMSTART; return;
	default: break;
	}

	akey = special_key(keycode, shift, ctrl);
	if (akey == AKEY_NONE && character >= 32 && character < 127) {
		if (ctrl && ((character >= 'a' && character <= 'z') || (character >= 'A' && character <= 'Z')
				|| (character >= '0' && character <= '9')))
			akey = (char_to_akey(character) & ~AKEY_SHFT) | AKEY_CTRL | (shift ? AKEY_SHFT : 0);
		else {
			akey = char_to_akey(character);
			if (akey != AKEY_NONE && ctrl)
				akey |= AKEY_CTRL;
		}
	}
	if (akey == AKEY_HELP || akey == AKEY_ATARI || akey == AKEY_CAPSTOGGLE || akey == AKEY_ESCAPE
			|| akey == AKEY_RETURN || akey == AKEY_SPACE)
		akey |= (shift ? AKEY_SHFT : 0) | (ctrl ? AKEY_CTRL : 0);
	if (akey != AKEY_NONE)
		press_key(akey, keycode);
}

/* ------------------------------------------------------------------ Atari800's platform functions */

int PLATFORM_Keyboard(void)
{
	INPUT_key_shift = frame_shift;
	INPUT_key_consol = frame_consol;
	if (pending_reset) {
		int key = pending_reset;
		pending_reset = 0;
		return key;
	}
	return frame_key;
}

int PLATFORM_PORT(int num)
{
	return num >= 0 && num < 2 ? frame_port[num] : 0xff;
}

int PLATFORM_TRIG(int num)
{
	return num >= 0 && num < 4 ? frame_trig[num] : 1;
}

void PLATFORM_Sleep(double s)
{
	(void)s;
}

input_template_t *LIBATARI800_Input_array = NULL;

/* sio.c's disk-activity hook for libatari800's host, called only when set; Rombie shows no disk light. */
void (*disk_activity_callback)(int drive, int operation) = NULL;

int LIBATARI800_Input_Initialise(int *argc, char *argv[])
{
	(void)argc;
	(void)argv;
	return TRUE;
}

void LIBATARI800_Mouse(void)
{
}

/* ------------------------------------------------------------------ input */

static int stick_bits(unsigned port)
{
	int bits = 0;
	int ax = input_state_cb(port, RETRO_DEVICE_ANALOG, RETRO_DEVICE_INDEX_ANALOG_LEFT, RETRO_DEVICE_ID_ANALOG_X);
	int ay = input_state_cb(port, RETRO_DEVICE_ANALOG, RETRO_DEVICE_INDEX_ANALOG_LEFT, RETRO_DEVICE_ID_ANALOG_Y);
	if (input_state_cb(port, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_UP) || ay < -ANALOG_DEAD_ZONE)
		bits |= 1;
	if (input_state_cb(port, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_DOWN) || ay > ANALOG_DEAD_ZONE)
		bits |= 2;
	if (input_state_cb(port, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_LEFT) || ax < -ANALOG_DEAD_ZONE)
		bits |= 4;
	if (input_state_cb(port, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_RIGHT) || ax > ANALOG_DEAD_ZONE)
		bits |= 8;
	return bits;
}

static void read_input(void)
{
	unsigned port;
	int pad_key = AKEY_NONE;
	int fire2 = 0;
	int consol = INPUT_CONSOL_NONE;
	int i;

	input_poll_cb();

	/* PORT 0 holds the first two sticks, a nibble each, active low, as libatari800/input.c packs them. */
	frame_port[0] = (~(stick_bits(0) | (stick_bits(1) << 4))) & 0xff;
	frame_port[1] = 0xff;
	frame_trig[2] = frame_trig[3] = 1;

	for (port = 0; port < 2; port++) {
		frame_trig[port] = input_state_cb(port, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_B) ? 0 : 1;
		if (is_5200) {
			if (input_state_cb(port, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_A))
				fire2 = 1;
			if (pad_key == AKEY_NONE) {
				if (input_state_cb(port, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_START))
					pad_key = AKEY_5200_START;
				else if (input_state_cb(port, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_SELECT))
					pad_key = AKEY_5200_PAUSE;
				else if (input_state_cb(port, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_X))
					pad_key = AKEY_5200_RESET;
			}
		}
		else {
			if (input_state_cb(port, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_START))
				consol &= ~INPUT_CONSOL_START;
			if (input_state_cb(port, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_SELECT))
				consol &= ~INPUT_CONSOL_SELECT;
		}
	}

	if (!is_5200) {
		static const int consol_bits[3] = {INPUT_CONSOL_OPTION, INPUT_CONSOL_SELECT, INPUT_CONSOL_START};
		for (i = 0; i < 3; i++) {
			if (consol_down[i] || consol_frames[i] > 0)
				consol &= ~consol_bits[i];
			if (consol_frames[i] > 0)
				consol_frames[i]--;
		}
	}

	frame_key = pad_key != AKEY_NONE ? pad_key : held_akey;
	if (held_frames > 0)
		held_frames--;
	if (held_released && held_frames == 0)
		held_akey = AKEY_NONE;

	frame_shift = is_5200 ? fire2 : (kb_lshift || kb_rshift);
	frame_consol = consol;
}

/* ------------------------------------------------------------------ libretro */

static void set_input_descriptors(void)
{
	static struct retro_input_descriptor desc_5200[] = {
#define PORT_5200(p) \
		{ p, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_UP, "Up" }, \
		{ p, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_DOWN, "Down" }, \
		{ p, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_LEFT, "Left" }, \
		{ p, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_RIGHT, "Right" }, \
		{ p, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_B, "Fire 1" }, \
		{ p, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_A, "Fire 2" }, \
		{ p, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_START, "Start" }, \
		{ p, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_SELECT, "Pause" }, \
		{ p, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_X, "Reset" }, \
		{ p, RETRO_DEVICE_ANALOG, RETRO_DEVICE_INDEX_ANALOG_LEFT, RETRO_DEVICE_ID_ANALOG_X, "Stick X" }, \
		{ p, RETRO_DEVICE_ANALOG, RETRO_DEVICE_INDEX_ANALOG_LEFT, RETRO_DEVICE_ID_ANALOG_Y, "Stick Y" },
		PORT_5200(0)
		PORT_5200(1)
		{ 0, 0, 0, 0, NULL }
	};
	static struct retro_input_descriptor desc_800[] = {
#define PORT_800(p) \
		{ p, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_UP, "Up" }, \
		{ p, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_DOWN, "Down" }, \
		{ p, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_LEFT, "Left" }, \
		{ p, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_RIGHT, "Right" }, \
		{ p, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_B, "Fire" }, \
		{ p, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_START, "Start" }, \
		{ p, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_SELECT, "Select" }, \
		{ p, RETRO_DEVICE_ANALOG, RETRO_DEVICE_INDEX_ANALOG_LEFT, RETRO_DEVICE_ID_ANALOG_X, "Stick X" }, \
		{ p, RETRO_DEVICE_ANALOG, RETRO_DEVICE_INDEX_ANALOG_LEFT, RETRO_DEVICE_ID_ANALOG_Y, "Stick Y" },
		PORT_800(0)
		PORT_800(1)
		{ 0, 0, 0, 0, NULL }
	};
	environ_cb(RETRO_ENVIRONMENT_SET_INPUT_DESCRIPTORS, is_5200 ? desc_5200 : desc_800);
}

void retro_set_environment(retro_environment_t cb)
{
	static const struct retro_variable vars[] = {
		{ "atari800_system", "Atari system; 800XL (64K)|130XE (128K)|400/800 (OS B)|5200" },
		{ "atari800_ntscpal", "Video standard; NTSC|PAL" },
		{ "atari800_internalbasic", "Internal BASIC; disabled|enabled" },
		{ NULL, NULL }
	};
	struct retro_log_callback logging;
	bool no_game = false;

	environ_cb = cb;
	cb(RETRO_ENVIRONMENT_SET_VARIABLES, (void *)vars);
	cb(RETRO_ENVIRONMENT_SET_SUPPORT_NO_GAME, &no_game);
	log_cb = cb(RETRO_ENVIRONMENT_GET_LOG_INTERFACE, &logging) ? logging.log : fallback_log;
}

void retro_set_video_refresh(retro_video_refresh_t cb) { video_cb = cb; }
void retro_set_audio_sample(retro_audio_sample_t cb) { audio_cb = cb; }
void retro_set_audio_sample_batch(retro_audio_sample_batch_t cb) { audio_batch_cb = cb; }
void retro_set_input_poll(retro_input_poll_t cb) { input_poll_cb = cb; }
void retro_set_input_state(retro_input_state_t cb) { input_state_cb = cb; }

unsigned retro_api_version(void)
{
	return RETRO_API_VERSION;
}

void retro_get_system_info(struct retro_system_info *info)
{
	memset(info, 0, sizeof(*info));
	info->library_name = "Atari800";
	info->library_version = PACKAGE_VERSION;
	info->valid_extensions = "a52|atr|xfd|xex|com|exe|car|rom|bin|bas|lst|cas|atx|dcm|pro";
	info->need_fullpath = true;
	info->block_extract = false;
}

void retro_get_system_av_info(struct retro_system_av_info *info)
{
	memset(info, 0, sizeof(*info));
	info->geometry.base_width = OUT_WIDTH;
	info->geometry.base_height = OUT_HEIGHT;
	info->geometry.max_width = OUT_WIDTH;
	info->geometry.max_height = OUT_HEIGHT;
	info->geometry.aspect_ratio = 4.0f / 3.0f;
	info->timing.fps = Atari800_tv_mode == Atari800_TV_PAL ? Atari800_FPS_PAL : Atari800_FPS_NTSC;
	info->timing.sample_rate = SAMPLE_RATE;
}

void retro_init(void)
{
}

void retro_deinit(void)
{
}

void retro_set_controller_port_device(unsigned port, unsigned device)
{
	(void)port;
	(void)device;
}

void retro_reset(void)
{
	if (running)
		Atari800_Coldstart();
}

bool retro_load_game(const struct retro_game_info *game)
{
	static char arg_store[8][4096];
	char *argv[32];
	int argc = 0;
	int stored = 0;
	const char *system_dir = NULL;
	const char *system = option_value("atari800_system", "800XL (64K)");
	const char *tv = option_value("atari800_ntscpal", "NTSC");
	const char *basic = option_value("atari800_internalbasic", "disabled");
	const char *ext;
	enum retro_pixel_format fmt = RETRO_PIXEL_FORMAT_XRGB8888;
	struct retro_keyboard_callback kb = { keyboard_cb };

#define ARG(s) (argv[argc++] = (char *)(s))
#define ROM_ARG(flag, name) \
	do { \
		if (system_dir != NULL && stored < 8) { \
			snprintf(arg_store[stored], sizeof(arg_store[stored]), "%s/%s", system_dir, name); \
			if (file_exists(arg_store[stored])) { \
				ARG(flag); \
				ARG(arg_store[stored++]); \
			} \
		} \
	} while (0)

	if (game == NULL || game->path == NULL)
		return false;
	if (!environ_cb(RETRO_ENVIRONMENT_SET_PIXEL_FORMAT, &fmt)) {
		log_cb(RETRO_LOG_ERROR, "Atari800: XRGB8888 is not supported.\n");
		return false;
	}

	is_5200 = strcmp(system, "5200") == 0;
	ext = extension(game->path);
	if (ext_is(ext, "a52"))
		is_5200 = 1;

	environ_cb(RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY, &system_dir);

	ARG("atari800");
	if (is_5200)
		ARG("-5200");
	else if (strcmp(system, "130XE (128K)") == 0)
		ARG("-xe");
	else if (strcmp(system, "400/800 (OS B)") == 0)
		ARG("-atari");
	else
		ARG("-xl");
	ARG(!is_5200 && strcmp(tv, "PAL") == 0 ? "-pal" : "-ntsc");
	ARG(strcmp(basic, "enabled") == 0 && !is_5200 ? "-basic" : "-nobasic");
	ARG("-audio16");
	ARG("-dsprate");
	ARG("44100");

	/* The player's own system ROMs, under the names Atari800 and libretro cores look for; without one
	   Atari800 falls back to its built-in Altirra replacement. */
	ROM_ARG("-5200_rom", "5200.rom");
	ROM_ARG("-xlxe_rom", "ATARIXL.ROM");
	ROM_ARG("-osb_rom", "ATARIOSB.ROM");
	ROM_ARG("-osa_rom", "ATARIOSA.ROM");
	ROM_ARG("-basic_rom", "ATARIBAS.ROM");

	if (ext_is(ext, "a52") || ext_is(ext, "car") || ext_is(ext, "rom") || ext_is(ext, "bin")) {
		static char type_str[16];
		if (!has_cart_header(game->path)) {
			int type = raw_cart_type(file_size(game->path), is_5200);
			if (type < 0) {
				log_cb(RETRO_LOG_ERROR, "Atari800: no cartridge type for a raw image of %ld bytes.\n",
				       file_size(game->path));
				return false;
			}
			snprintf(type_str, sizeof(type_str), "%d", type);
			ARG("-cart-type");
			ARG(type_str);
		}
		ARG("-cart");
		ARG(game->path);
	}
	else
		ARG(game->path);
	argv[argc] = NULL;
#undef ROM_ARG
#undef ARG

	libatari800_clear_input_array(&input_array);
	held_akey = frame_key = AKEY_NONE;
	held_released = 1;
	pending_reset = 0;

	if (!libatari800_init(argc, argv) || libatari800_error_code != 0) {
		log_cb(RETRO_LOG_ERROR, "Atari800: could not start (%s).\n", libatari800_error_message());
		return false;
	}
	Screen_show_atari_speed = FALSE;
	Screen_show_disk_led = FALSE;
	Screen_show_sector_counter = FALSE;
	Screen_show_1200_leds = FALSE;
	running = 1;

	environ_cb(RETRO_ENVIRONMENT_SET_KEYBOARD_CALLBACK, &kb);
	set_input_descriptors();
	return true;
}

bool retro_load_game_special(unsigned game_type, const struct retro_game_info *info, size_t num_info)
{
	(void)game_type;
	(void)info;
	(void)num_info;
	return false;
}

void retro_unload_game(void)
{
	if (running) {
		libatari800_exit();
		running = 0;
	}
}

unsigned retro_get_region(void)
{
	return Atari800_tv_mode == Atari800_TV_PAL ? RETRO_REGION_PAL : RETRO_REGION_NTSC;
}

static void output_video(void)
{
	const UBYTE *screen = (const UBYTE *)Screen_atari;
	uint32_t *out = frame_buf;
	int x, y;
	for (y = 0; y < OUT_HEIGHT; y++) {
		const UBYTE *line = screen + y * Screen_WIDTH + OUT_X;
		for (x = 0; x < OUT_WIDTH; x++)
			*out++ = (uint32_t)Colours_table[line[x]] & 0xffffff;
	}
	video_cb(frame_buf, OUT_WIDTH, OUT_HEIGHT, OUT_WIDTH * sizeof(uint32_t));
}

static void output_audio(void)
{
	const UBYTE *buf = libatari800_get_sound_buffer();
	int len = libatari800_get_sound_buffer_len();
	int channels = libatari800_get_num_sound_channels();
	int size = libatari800_get_sound_sample_size();
	int frames, i;

	if (buf == NULL || len <= 0 || channels < 1 || size < 1)
		return;
	frames = len / (channels * size);
	if (frames > (int)(sizeof(audio_buf) / sizeof(audio_buf[0]) / 2))
		frames = sizeof(audio_buf) / sizeof(audio_buf[0]) / 2;
	for (i = 0; i < frames; i++) {
		int16_t l, r;
		if (size == 2) {
			const int16_t *s = (const int16_t *)buf + i * channels;
			l = s[0];
			r = channels > 1 ? s[1] : s[0];
		}
		else {
			const UBYTE *s = buf + i * channels;
			l = (int16_t)((s[0] - 128) << 8);
			r = channels > 1 ? (int16_t)((s[1] - 128) << 8) : l;
		}
		audio_buf[2 * i] = l;
		audio_buf[2 * i + 1] = r;
	}
	audio_batch_cb(audio_buf, frames);
}

void retro_run(void)
{
	read_input();
	libatari800_next_frame(&input_array);
	output_video();
	output_audio();
}

size_t retro_serialize_size(void)
{
	return sizeof(state_buf);
}

bool retro_serialize(void *data, size_t size)
{
	if (!running || size < sizeof(state_buf))
		return false;
	memset(&state_buf, 0, sizeof(state_buf));
	libatari800_get_current_state(&state_buf);
	memcpy(data, &state_buf, sizeof(state_buf));
	return true;
}

bool retro_unserialize(const void *data, size_t size)
{
	if (!running || size < sizeof(state_buf))
		return false;
	memcpy(&state_buf, data, sizeof(state_buf));
	libatari800_restore_state(&state_buf);
	return true;
}

void retro_cheat_reset(void)
{
}

void retro_cheat_set(unsigned index, bool enabled, const char *code)
{
	(void)index;
	(void)enabled;
	(void)code;
}

void *retro_get_memory_data(unsigned id)
{
	return id == RETRO_MEMORY_SYSTEM_RAM && running ? libatari800_get_main_memory_ptr() : NULL;
}

size_t retro_get_memory_size(unsigned id)
{
	return id == RETRO_MEMORY_SYSTEM_RAM && running ? 65536 : 0;
}
