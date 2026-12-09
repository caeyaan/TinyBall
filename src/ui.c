// TinyBall  base + some ui and neat stuff

#include <raylib.h>
#include "../include/raygui.h"
#include "../include/core.h"
#include <string.h>


// Currently it's exactly the same as TinyBall base:
int main(void)
{
    trackSize = (iVector2) {60, 40};
    Pixel track[trackSize.x][trackSize.y];

    int ContinousKeyboardInput = 1;
    int editMode = 1;
    // init
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(INITIAL_SCREEN_WIDTH, INITIAL_SCREEN_HEIGHT, "TinyBall");
    ClearTrack(track);
    // config
    SetTargetFPS(60);
    //SetExitKey(KEY_Q); // esc might be better
    GuiLoadStyle("./assets/style.rgs"); // todo: ~/.config/tinyball/style.rgs
    while (!WindowShouldClose()) {
        if (ContinousKeyboardInput)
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

        if (curState == CHOOSE_FILENAME) {
            ContinousKeyboardInput = 0;
            GuiTextBox((Rectangle){20, 20, 200, 48}, filename, sizeof(filename), editMode);

            if (editMode && IsKeyPressed(KEY_ENTER))
            {
                editMode = false;
                curState = DRAWING;
                ContinousKeyboardInput = 1;

                if (strlen(filename) + sizeof ".png" <= sizeof filename)
                    strcat(filename, ".png");

                ExportTrack(track);
            }
        }

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
