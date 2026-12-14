#!/bin/sh
# Builds RetroArch for Emscripten with Atari800 (the Atari 5200 and the 8-bit computers) through Rombie's own
# libretro port (port/): the files Rombie serves from its public/cores/. Of libretro-atari800 it uses only
# the Atari800 emulator (atari800/), never the repo's libretro/ folder, whose files carry a non-commercial
# license or state none (README.md). It follows libretro's own recipe otherwise (ci-templates,
# emscripten-static.yml): the core is built as libretro_emscripten.bc and linked by RetroArch's
# Makefile.emscripten.
# Run from the repo root (see README.md):
#   docker build -t rombie-atari800 atari800
#   docker run --rm -v "${PWD}:/repo" rombie-atari800 sh /repo/atari800/build.sh
# Output: atari800/out/atari800_libretro.js and .wasm, and SHA256SUMS.
set -eu
REPO=/repo
W=/work
OUT=$REPO/atari800/out
N=$(nproc)

# Copies a submodule, and every submodule inside it, to a work folder, so the checkout stays clean and a
# Windows checkout's line endings never reach the compiler: from git when the folder is a checked-out
# submodule (exactly the commit its parent pins), as plain files in a release's source archive.
copy_tree() { # repo-path work-dir
  mkdir -p "$2"
  if [ -e "$REPO/$1/.git" ]; then
    head=$(git -C "$REPO/$1" rev-parse HEAD)
    echo "$1 at $head"
    git -C "$REPO/$1" -c core.autocrlf=false archive HEAD | tar -x -C "$2"
    git -C "$REPO/$1" ls-tree -r HEAD | awk '$2 == "commit" {print $3, $4}' | while read -r pinned sub; do
      if [ -e "$REPO/$1/$sub/.git" ]; then
        [ "$(git -C "$REPO/$1/$sub" rev-parse HEAD)" = "$pinned" ] || { echo "$1/$sub is not at $pinned (git submodule update --init --recursive)"; exit 1; }
      fi
      copy_tree "$1/$sub" "$2/$sub"
    done
  elif [ -n "$(ls -A "$REPO/$1" 2>/dev/null)" ]; then
    cp -a "$REPO/$1/." "$2/"
    echo "$1 from the source archive"
  else
    echo "$1 is empty (git submodule update --init)"; exit 1
  fi
}

# The top-level folders are checked against what the repo pins, as snes/build.sh does.
for p in atari800/RetroArch atari800/libretro-atari800; do
  if [ -e "$REPO/$p/.git" ]; then
    head=$(git -C "$REPO/$p" rev-parse HEAD)
    pinned=$(git -C "$REPO" ls-files -s "$p" | awk '{print $2}')
    if [ -n "$pinned" ] && [ "$pinned" != "$head" ]; then
      echo "$p is at $head, but the repo pins $pinned (git submodule update)"; exit 1
    fi
  fi
done

rm -rf "${W:?}"
copy_tree atari800/RetroArch "$W/RetroArch"
copy_tree atari800/libretro-atari800 "$W/libretro-atari800"
mkdir -p "$W/port"
cp -a "$REPO/atari800/port/." "$W/port/"

# Only the Atari800 emulator stays: everything else in libretro-atari800 goes, so nothing compiled can
# include it, the same as a release's source archive (make-source-archive.sh). roms/altirra_5200_charset.c
# states no license; with EMUOS_ALTIRRA set it would compile to nothing anyway.
find "$W/libretro-atari800" -mindepth 1 -maxdepth 1 ! -name atari800 -exec rm -rf {} +
rm -f "$W/libretro-atari800/atari800/src/roms/altirra_5200_charset.c"
echo "kept libretro-atari800/atari800 only, without src/roms/altirra_5200_charset.c"

# RetroArch puts __DATE__ in its version info; fixing the date at RetroArch's commit
# (2025-11-17 13:22:57 UTC) keeps rebuilds byte for byte the same.
export SOURCE_DATE_EPOCH=1763385777

(cd "$W" && emmake make -f port/Makefile -j"$N" SRC=libretro-atari800/atari800/src RA=RetroArch)
cp "$W/atari800_libretro_emscripten.bc" "$W/RetroArch/libretro_emscripten.bc"
# HAVE_7ZIP=0: Rombie hands RetroArch the game's own file only, so no .7z support.
(cd "$W/RetroArch" && emmake make -f Makefile.emscripten -j"$N" HAVE_7ZIP=0 LIBRETRO=atari800)

rm -rf "${OUT:?}"
mkdir -p "$OUT"
cp "$W/RetroArch/atari800_libretro.js" "$W/RetroArch/atari800_libretro.wasm" "$OUT/"
(cd "$OUT" && sha256sum atari800_libretro.js atari800_libretro.wasm | tee SHA256SUMS)
