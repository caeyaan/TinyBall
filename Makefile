.DEFAULT_GOAL = all

# Change these depending on where you cloned raylib
RAYLIB_LINUX_HEADERS = $(HOME)/Desktop/Projects/C/raylib/raylib-src/src
RAYLIB_LINUX_LIBS    = $(HOME)/Desktop/Projects/C/raylib/raylib-src/src
RAYLIB_WIN_HEADERS   = $(HOME)/Desktop/Projects/C/raylib/raylib-win-src/src
RAYLIB_WIN_LIBS      = $(HOME)/Desktop/Projects/C/raylib/raylib-win-src/src

.PHONY: base base-linux base-windows ui ui-linux ui-win salute

all:
	make .PHONY

# I don't know how to make Makefiles.

# BASE

base: ./build/TinyBall_base
./build/TinyBall_base: ./src/core.c ./src/base.c ./include/core.h
	mkdir -p build
	gcc src/base.c src/core.c \
		-o build/TinyBall_base \
		-Wall -Wextra -Wno-unused-parameter -Wno-switch \
		-lm -lraylib

base-linux: ./build/TinyBall_base_linux
./build/TinyBall_base_linux: ./src/core.c ./src/base.c ./include/core.h
	mkdir -p build
	gcc src/base.c src/core.c \
		-o build/TinyBall_base_linux \
		-I"$(RAYLIB_LINUX_HEADERS)" -L"$(RAYLIB_LINUX_LIBS)" \
		-Wall -Wextra -Wno-unused-parameter -Wno-switch \
		-Wl,-Bstatic -lraylib \
		-Wl,-Bdynamic -lm -lpthread -ldl -lrt -lX11 -lGL

base-win: ./build/TinyBall_base_win.exe
./build/TinyBall_base_win.exe: ./src/core.c ./src/base.c ./include/core.h
	mkdir -p build
	x86_64-w64-mingw32-gcc \
		src/base.c src/core.c \
		-o build/TinyBall_base_win.exe \
		-I"$(RAYLIB_WIN_HEADERS)" -L"$(RAYLIB_WIN_LIBS)" \
		-Wall -Wextra -Wno-unused-parameter -Wno-switch \
		-static -lraylib -lopengl32 -lgdi32 -lwinmm -lm


# UI

ui: ./build/TinyBall_ui
./build/TinyBall_ui: ./src/core.c ./src/ui.c ./include/core.h
	mkdir -p build
	gcc src/ui.c src/core.c \
		-o build/TinyBall_ui \
		-Wall -Wextra -Wno-unused-parameter -Wno-switch \
		-lm -lraylib

ui-linux: ./build/TinyBall_ui_linux
./build/TinyBall_ui_linux: ./src/core.c ./src/ui.c ./include/core.h
	mkdir -p build
	gcc src/ui.c src/core.c \
		-o build/TinyBall_ui_linux \
		-I"$(RAYLIB_LINUX_HEADERS)" -L"$(RAYLIB_LINUX_LIBS)" \
		-Wall -Wextra -Wno-unused-parameter -Wno-switch \
		-Wl,-Bstatic -lraylib \
		-Wl,-Bdynamic -lm -lpthread -ldl -lrt -lX11 -lGL

ui-win: ./build/TinyBall_ui_win.exe
./build/TinyBall_ui_win.exe: ./src/core.c ./src/ui.c ./include/core.h
	mkdir -p build
	x86_64-w64-mingw32-gcc \
		src/ui.c src/core.c \
		-o build/TinyBall_ui_win.exe \
		-I"$(RAYLIB_WIN_HEADERS)" -L"$(RAYLIB_WIN_LIBS)" \
		-Wall -Wextra -Wno-unused-parameter -Wno-switch \
		-static -lraylib -lopengl32 -lgdi32 -lwinmm -lm


# GIF EDITOR (future)

# OTHER

salute:
	clear
	echo All done :D
