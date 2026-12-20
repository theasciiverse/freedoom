<p align="center"><a href="https://asciiverse.sh"><img src="https://asciiverse.sh/img/logo.png" alt="Asciiverse: where text comes alive" width="396"></a></p>

> Part of [Asciiverse](https://asciiverse.sh), a free collection of over 400 terminal games and programs, old and new, installed and launched by one small client, [av](https://asciiverse.sh/get-av.html). To play this one: `av install freedoom`

# Freedoom in the terminal

Freedoom's two complete games, played in your terminal in full colour, two
pixels to a character, with music, sound effects, the mouse and gamepads. Packaged for
the [Asciiverse](https://asciiverse.sh) catalog.

- **Freedoom: Phase 1**: four episodes
- **Freedoom: Phase 2**: one long campaign of 32 levels

## Playing

Run `freedoom`. It plays Phase 1; `freedoom -iwad freedoom2.wad` plays
Phase 2. The bigger the terminal window, the sharper the picture, and a
wide window gets a wide view: up to 21:9, seeing more to the sides (Options,
Widescreen turns it off). A terminal
that reports key releases (Ghostty, kitty, WezTerm, foot) gives exact
movement and lets Ctrl, Shift and Alt fire, run and strafe.

- **Arrow keys**: move and turn; **,** and **.**: strafe
- **Space**: fire; **E**: use doors and switches; **]**: run
- **1** to **7**: weapons; **Tab**: map; **Esc**: menu
- Mouse: move it left and right to turn (across the whole window is once
  round; Mouse sensitivity in Options sets it), left button fires, right
  button held strafes, middle button walks forward, a double click of
  either uses, the wheel changes weapon. In the menu, left chooses, right
  goes back and the wheel moves up and down. Hold Shift to select text
  as usual; `-nomouse` leaves the mouse to the terminal
- Gamepad, on Linux: left stick moves and strafes, right stick turns, **RT**
  fires, **LT** runs, **A** uses, **LB**/**RB** change weapons, **Back** is the
  map and **Start** the menu

Options: `-skill 1` to `-skill 5`, `-warp E M` (`-warp M` in Phase 2),
`-nosound`, `-nomusic`, and `-chars ascii|block|braille` for the engine's
other looks. Settings and saved games are kept in
`~/.local/share/freedoom`, where `.default.cfg` holds the key bindings.

## Building

    sh asciiverse/build.sh && sh asciiverse/freedoom.sh && sh asciiverse/stage.sh
    stage/freedoom

## Credits

- **Engine: [doom-ascii](https://github.com/wojciech-graj/doom-ascii)** by
  Wojciech Graj, the terminal port this is built on; its own README is
  [README.upstream.md](README.upstream.md). It is a port of
  [doomgeneric](https://github.com/ozkl/doomgeneric) (ozkl), from
  [Chocolate Doom](https://www.chocolate-doom.org) (Simon Howard and
  contributors), from the engine source id Software released in 1997.
- **Game data: [Freedoom](https://freedoom.github.io)**, by the Freedoom
  project (FREEDOOM-CREDITS.txt).
- **Music**: Chocolate Doom's OPL player with Nuked OPL3 (Alexey
  Khokholov); sound through [miniaudio](https://miniaud.io).
- **chafa pictures**: [chafa](https://hpjansson.org/chafa/) by Hans Petter
  Jansson, on [GLib](https://gitlab.gnome.org/GNOME/glib); notices in
  `licenses/THIRD-PARTY-NOTICES.md`.
- Asciiverse's changes (sound, music, key releases, the pictures, the
  mouse, gamepads) are listed in [PATCHES.md](PATCHES.md).

## Licences

The engine is GPL-2.0-or-later (LICENSE); Freedoom is BSD-3-Clause
(FREEDOOM-COPYING.txt). The released game links in chafa
(LGPL-3.0-or-later) and GLib (LGPL-2.1-or-later), so as a whole it is
distributed under GPL-3.0-or-later (`licenses/GPL-3.0.txt`); the other
licences and notices are in `licenses/`.
