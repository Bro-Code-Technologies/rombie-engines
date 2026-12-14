# Builds Rombie's libretro port of Atari800 as atari800_libretro_emscripten.bc, the archive RetroArch's
# Makefile.emscripten links. It compiles Atari800's own sources (src/, the files src/Makefile.am lists
# for libatari800 with this port's config.h) and the port, and nothing from libretro-atari800's libretro/
# folder. Run by build.sh under emmake:
#   emmake make -f port/Makefile SRC=<atari800/src> RA=<RetroArch>
# Copyright (C) 2026 Bro Code Technologies. GPL-2.0-or-later, as the port.

SRC ?= ../libretro-atari800/atari800/src
RA ?= ../RetroArch
PORT := $(dir $(lastword $(MAKEFILE_LIST)))
OBJ_DIR ?= obj
TARGET := atari800_libretro_emscripten.bc

CORE := \
	acidtest.c afile.c antic.c atari.c binload.c cartridge.c cartridge_info.c cassette.c compfile.c \
	cfg.c cpu.c crc32.c devices.c esc.c gtia.c img_tape.c log.c memory.c monitor.c pbi.c pia.c pokey.c \
	rtime.c sio.c sysrom.c util.c \
	pokeysnd.c mzpokeysnd.c remez.c sound.c \
	input.c statesav.c \
	artifact.c colours.c colours_ntsc.c colours_pal.c colours_external.c screen.c cycle_map.c \
	roms/altirra_5200_os.c roms/altirraos_800.c roms/altirraos_xl.c roms/altirra_basic.c \
	libatari800/api.c libatari800/main.c libatari800/init.c libatari800/exit.c libatari800/video.c \
	libatari800/statesav.c libatari800/sound.c

# One flat object name per source (libatari800/sound.c is libatari800_sound.o), since an archive keeps
# only the base name and sound.c and statesav.c are in both folders.
flat = $(OBJ_DIR)/$(subst /,_,$(1:.c=.o))
OBJS := $(foreach f,$(CORE),$(call flat,$(f))) $(OBJ_DIR)/port_atari800_libretro.o

CFLAGS ?= -O2
CFLAGS += -DNDEBUG -std=gnu99 -Wall -Wno-unused-function -Wno-unused-variable -Wno-unused-but-set-variable
# Atari800's sources see this port's config.h and their own headers only; the port also sees libretro.h.
INCLUDES := -I$(PORT) -I$(SRC)

all: $(TARGET)

$(TARGET): $(OBJS)
	rm -f $@
	$(AR) rcs $@ $(OBJS)

define core_rule
$(call flat,$(1)): $(SRC)/$(1) $(PORT)config.h
	@mkdir -p $(OBJ_DIR)
	$$(CC) $$(CFLAGS) $(INCLUDES) -c $$< -o $$@
endef
$(foreach f,$(CORE),$(eval $(call core_rule,$(f))))

$(OBJ_DIR)/port_atari800_libretro.o: $(PORT)atari800_libretro.c $(PORT)config.h
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -I$(RA)/libretro-common/include -c $< -o $@

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

.PHONY: all clean
