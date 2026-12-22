#!/bin/sh
# Windows (MSYS2, CC set): upstream's own Windows build of the engine
# (Makefile, PLATFORM=win64: its console picture and keyboard, no sound),
# built with clang (LTO through lld) and linked statically, with
# asciiverse/win/start.c in front of upstream's main() (PATCHES.md). Then
# lays out the av archive in stage/: freedoom.exe at the top, the WADs and
# the engine's key settings (default.cfg) beside it.
set -eu
cd "$(dirname "$0")/.."
rm -rf _win64 stage && mkdir -p build
"$CC" -O2 -c asciiverse/win/start.c -o build/av_start.o
CFLAGS="-Dmain=av_engine_main" LDFLAGS="-fuse-ld=lld -static -s" \
  LIBS="$(cygpath -m "$PWD/build/av_start.o")" \
  make -j"$(nproc)" PLATFORM=win64 CC="$CC"
sh asciiverse/freedoom.sh
mkdir -p stage
cp _win64/game/doom-ascii.exe stage/freedoom.exe
cp src/.default.cfg stage/default.cfg
cp freedoom/freedoom1.wad freedoom/freedoom2.wad stage/
cp freedoom/COPYING.txt stage/FREEDOOM-COPYING.txt
cp freedoom/CREDITS.txt stage/FREEDOOM-CREDITS.txt
cp README.md README.upstream.md LICENSE PATCHES.md stage/
