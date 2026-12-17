// TinyBall base source, with main entry point.

#include <raylib.h>
#include "../include/raygui.h"
#include "../include/core.h"
#include <string.h>


void SetDefaultFilename()
{
    filename[0] = 'T'; filename[1] = 'R'; filename[2] = 'A';
    filename[3] = 'C'; filename[4] = 'K'; filename[5] = '.';
    filename[6] = 'p'; filename[7] = 'n'; filename[8] = 'g';
}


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

    ImportTrack(track, "TRACK.png");
    // config
    SetTargetFPS(60);
    SetExitKey(KEY_Q); // esc might be better
    GuiLoadStyle("../assets/style.rgs");

    SetDefaultFilename();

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
