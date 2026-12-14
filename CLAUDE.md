# Freedoom (Asciiverse packaging of doom-ascii)

doom-ascii 0.3.2 by Wojciech Graj, the Doom engine in the terminal, played
with Freedoom (BSD-3-Clause game data, fetched at build time), packaged for
the Asciiverse catalog as **Freedoom**. Upstream is active
(github.com/wojciech-graj/doom-ascii, remote `upstream`); `main` is their
`v0.3.2` tag plus ours. PATCHES.md lists every change.

- Ours: exact key releases (kitty keyboard protocol, else inferred), the
  mouse (SGR reports, pixels via 1016 where offered; `-nomouse`),
  the half-block picture (`-chars half`) and the other pictures,
  widescreen up to 21:9 (`SCREENWIDTH` is a variable, `ORIGWIDTH` 320,
  arrays by `MAXWIDTH`; PATCHES.md), chafa's
  linked in statically in releases (`AV_CHAFA_STATIC=1`; the release is
  then GPL-3.0-or-later, notices in `asciiverse/licenses/`), sound effects and OPL music via
  miniaudio and Chocolate Doom 3.1.1's OPL code, gamepads on Linux
  (`av_pad.c`, raw evdev). All in `src/asciiverse/`
  (its README.md lists the files and sources), hooked in by small marked
  edits to `Makefile`, `src/i_sound.c`, `src/doomgeneric_ascii.c`, and for
  the pad `src/i_joystick.c`, `src/i_video.c`, `src/g_game.c`, `src/m_menu.c`,
  for the mouse `src/i_input.c`.
- Testing the pad without one: `asciiverse/test-pad.c` makes a virtual
  Xbox-style pad through `/dev/uinput`, driven by lines on stdin (`b 0x130 1`,
  `a 0 32767`, `s 200`); run the game with `2>pad.log` to see what it got.
- Name: **Freedoom** (catalog id, command, archive and repo `freedoom`),
  for trademark reasons: DOOM is id Software's registered mark, and it
  plays Freedoom, no id data. doom-ascii is credited as the engine in
  README.md (upstream's README is README.upstream.md). Never "Doom" in a
  title of ours. Renamed with David 2026-11-01 (it was listed as doom-ascii).
  The build still makes `_unix/game/doom-ascii` (upstream's Makefile);
  stage.sh installs it as `lib/freedoom`.
- `origin` is github.com/theasciiverse/freedoom. Release: tag
  `v0.3.2-av.<n>` and push it.
- Build: `sh asciiverse/build.sh` (needs a C compiler and make), then
  `sh asciiverse/freedoom.sh && sh asciiverse/stage.sh`. Linux builds are
  glibc, not static: miniaudio loads ALSA/PulseAudio at run time.
- Testing sound without speakers: build with
  `CFLAGS="-DMA_ENABLE_ONLY_SPECIFIC_BACKENDS -DMA_ENABLE_NULL" make PLATFORM=nulltest`
  and run with `AV_AUDIO_DUMP=<file>` (raw s16 stereo, 44.1 kHz).
- The start script runs the game from ~/.local/share/freedoom (its config
  and saves go to the current folder).
- Preview: `python3 asciiverse/record-preview.py` (needs pyte).
- The Makefile tracks no header dependencies: after changing a header
  (`i_video.h`, `r_defs.h`, ...), `make clean` first, or old objects keep
  the old sizes (LTO warns "type ... does not match original declaration").
- `key_pause` and other newer keys live in the second config,
  `doom-asciidoom.cfg` (`-extraconfig FILE` in tests), not `.default.cfg`.
