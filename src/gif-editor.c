// Gif editor supporting frame editing through TinyBall

#include <raylib.h>
#include "../include/raygui.h"
#include "../include/core.h"


// Currently it's exactly the same as TinyBall base:
int main(void)
{
    trackSize = (iVector2) {60, 40};
    Pixel track[trackSize.x][trackSize.y];
    // init
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(INITIAL_SCREEN_WIDTH, INITIAL_SCREEN_HEIGHT, "TinyBall");
    ClearTrack(track);
    // config
    SetTargetFPS(60);
    //SetExitKey(KEY_Q); // esc might be better
    GuiLoadStyle("../assets/style.rgs");
    while (!WindowShouldClose()) {
        GetInputKeyboard(track);
        GetInputMouse(track);

        ResizeDrawnCanvas(GetScreenWidth(), GetScreenHeight());

        BeginDrawing();

            ClearBackground(BLACK);
            DrawPixels(track);

            if (curState == COLOR_PICKER) {
                GuiColorPicker(
                    (Rectangle) {60, 60, 420, 420,},
                    "pick yo color big boi!", &penColor
                );
            }

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
