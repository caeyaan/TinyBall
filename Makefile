# I don't know how to make Makefiles.
./build/TinyBall: ./src/main.c
	gcc src/main.c -o build/TinyBall -Wall -Wextra -lraylib -lm\
		-Wno-unused-parameter
