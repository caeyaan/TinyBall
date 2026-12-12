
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
* `p` equip pen tool
* `b`  equip bucket tool
* `v` equip color picker tool
* `B` replace a color with another (in the whole canvas)

> [!NOTE]
> The upper-case letters require shift to be pressed too.
