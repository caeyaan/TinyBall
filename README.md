
<p align="center">
  <img src="./assets/logo%20smoll.png" alt="TinyBall!"4000">
</p>

# TinyBall

A tiny pixel art utility, built with Raylib in C.

It comes with multiple "flavours":
- **TinyBall *base***: a simple pixel art editor, which happens to be the base of the other ones.
- **TinyBall *ui***: a more advanced pixel art editor with an actual UI.
- **TinyBall *gif editor***: a gif editor (not started yet).

#### Disclaimer

I'm making this for fun and learning! Don't expect much from this project.

## Installation

Download the Linux or Windows binaries from the [releases page](https://github.com/caeyaan/TinyBall/releases/) (x86_64), or compile it from source.

If you have raylib installed system wide, on Linux:
```sh
gcc src/main.c -o build/TinyBall -Wall -Wextra -Wno-unused-parameter \
    -lm -lraylib
```

## Keybinds

**General**:
* `f` fullscreen
* `S` save (currently to "TRACK.png" by default)
* `R` reset camera offset and zoom

**Drawing**:
* `+` increment pen size
* `-` decrement pen size
* `C` clear screen
* `w` open color picker

**Tools**:
* `p` pen tool
* `b` bucket tool
* `v` color picker tool
* `B` replace a color with another (in the whole canvas)
* `l` line tool
* `r` rectangle tool

There's also an *hand pseudo-tool*, which you can use with `h`. It also hides ui in TinyBall ui.

> [!NOTE]
> The upper-case letters require shift to be pressed too.

----------

Below are the main features of the 3 TinyBall flavours.

### TinyBall base

TinyBall base has no ui. However, it supports automatic import at start, from "TRACK.png" in current working directory.
Import is unsafe; i'm still figuring it out, so that's why it's only on base flavour right now.

### TinyBall ui

TinyBall ui has, guess what... a graphical user interface!
Right now it:
* shows whether you're using the pen or the bucket tools
* shows a nice tool preview

### TinyBall gif editor

Non-existent.
