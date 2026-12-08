# Change these depending on where you clones raylib
RAYLIB_HEADERS = $(HOME)/Desktop/Projects/C/raylib/raylib-src/src
RAYLIB_LINKER = $(HOME)/Desktop/Projects/C/raylib/raylib-src/src

# I don't know how to make Makefiles.
./build/TinyBall: ./src/main.c ./include/raygui.h
	mkdir -p ./build/
	gcc src/main.c -o build/TinyBall \
		-I"$(RAYLIB_HEADERS)" -L"$(RAYLIB_LINKER)" \
 		-Wall -Wextra -Wno-unused-parameter \
		-Wl,-Bstatic -lraylib \
		-Wl,-Bdynamic -lm -lpthread -ldl -lrt -lX11 -lGL
