/*
 * config.h - Atari800's build configuration for Rombie's libretro port
 *
 * Copyright (C) 2026 Bro Code Technologies
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * Written for Rombie from the names Atari800's own sources test (src/Makefile.am, and the #if lines in
 * the files port/Makefile compiles), in place of configure's output: Atari800 built as libatari800, its
 * headless library, for Emscripten, with sound and nothing that reaches outside the emulated machine.
 */

#ifndef ROMBIE_ATARI800_CONFIG_H_
#define ROMBIE_ATARI800_CONFIG_H_

#define PACKAGE_NAME "Atari800"
#define PACKAGE_VERSION "7.3.0"
#define PACKAGE_STRING "Atari800 7.3.0"
#define PACKAGE_TARNAME "atari800"

/* The target: libatari800, driven a frame at a time by port/atari800_libretro.c. */
#define LIBATARI800 1

/* libatari800/init.c defines this and libatari800/main.c calls it, but init.h doesn't declare it, and
   Emscripten's clang refuses a call to an undeclared function. Every libatari800 file includes this file
   first, so the declaration goes here and Atari800's sources stay as they are. */
int LIBATARI800_ReadConfig(char *option, char *parameters);

/* Emulation */
#define NEW_CYCLE_EXACT 1
#define EMUOS_ALTIRRA 1

/* Sound: POKEY through sound.c's synchronised buffer, written out once a frame
   (libatari800/sound.c), so no SOUND_CALLBACK. */
#define SOUND 1
#define SOUND_THIN_API 1
#define CONSOLE_SOUND 1

/* Atari800's own config file options for this platform, and its own sleep, which does nothing: RetroArch
   paces each frame. */
#define SUPPORTS_PLATFORM_CONFIGURE 1
#define SUPPORTS_PLATFORM_CONFIGSAVE 1
#define SUPPORTS_PLATFORM_SLEEP 1

/* What Emscripten's libc has */
#define STDC_HEADERS 1
#define HAVE_STDINT_H 1
#define HAVE_INTTYPES_H 1
#define HAVE_UNISTD_H 1
#define HAVE_ERRNO_H 1
#define HAVE_FCNTL_H 1
#define HAVE_DIRENT_H 1
#define HAVE_OPENDIR 1
#define HAVE_SYS_STAT_H 1
#define HAVE_SYS_TIME_H 1
#define HAVE_TIME_H 1
#define TIME_WITH_SYS_TIME 1
#define HAVE_STRINGS_H 1
#define HAVE_STRCASECMP 1
#define HAVE_STRNCPY 1
#define HAVE_STRSTR 1
#define HAVE_STRERROR 1
#define HAVE_VSNPRINTF 1
#define HAVE_SNPRINTF 1
#define HAVE_STAT 1
#define HAVE_GETCWD 1
#define HAVE_GETTIMEOFDAY 1
#define HAVE_TIME 1
#define HAVE_LOCALTIME 1
#define HAVE_FDOPEN 1
#define HAVE_FFLUSH 1
#define HAVE_MKSTEMP 1
#define HAVE_REWIND 1
#define HAVE_TMPFILE 1
#define HAVE_UNLINK 1
#define HAVE_RENAME 1
#define HAVE_MKDIR 1
#define HAVE_RMDIR 1
#define HAVE_CHMOD 1
#define HAVE_ROUND 1

/* Left off on purpose:
   HAVE_SETJMP: libatari800 would end a frame at a BRK instruction, which games use;
   HAVE_LIBZ: gzipped disk images (.atz, .xfz) are not among the files Rombie hands the core;
   HAVE_SYSTEM, HAVE_SIGNAL_H: nothing to run or signal in a browser;
   the monitor's extras, the PBI and 80-column cards, the hard disk, the Voice Box and 1450XLD (votrax.c),
   the R: device, NetSIO, recording, screenshots, the NTSC filter and PAL blending. */

#endif /* ROMBIE_ATARI800_CONFIG_H_ */
