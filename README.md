# TinyBall

A tiny pixel art utility, built with Raylib in C.

#### Disclaimer

I'm making this for fun! Don't expect much from this project.

## Installation

Download the Linux or Windows binaries from the [releases page](https://github.com/caeyaan/TinyBall/releases/). Or compile it from source.

If you have raylib installed system wide:
```sh
gcc src/main.c -o build/TinyBall -Wall -Wextra -Wno-unused-parameter \
    -lm -lraylib # You might want to change this part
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

## Configuration

Right now, you can only edit the `Key` enum in `./src/main.c` to configure the keybinds.
