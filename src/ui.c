// TinyBall  base + some ui and neat stuff

#include <raylib.h>
#include "../include/raygui.h"
#include "../include/core.h"
#include <string.h>

// TODO: bundle textures as C code
//      https://www.reddit.com/r/raylib/comments/ub09iq/how_to_bundle_assets_with_compiled_executable/
//
//      Also C23 has some #embed now:
//      https://thephd.dev/finally-embed-in-c23

// Currently it's exactly the same as TinyBall base:
int main(void)
{
    trackSize = (iVector2) {60, 40};
    Pixel track[trackSize.x][trackSize.y];

    int ContinousKeyboardInput = 1;
    int editMode = 1;

    // assets
    constexpr unsigned char logoRaw[] = {
        #embed "../assets/logo smoll.png"
    };
    Image bufImage = LoadImageFromMemory(".png", logoRaw, sizeof logoRaw);
    Texture logo = LoadTextureFromImage(bufImage);
    UnloadImage(bufImage); // don't use bufImage afterwards!!

    // init
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(INITIAL_SCREEN_WIDTH, INITIAL_SCREEN_HEIGHT, "TinyBall");
    ClearTrack(track);

    // config
    SetTargetFPS(60);
    //SetExitKey(KEY_Q); // esc might be better
    GuiLoadStyle("./assets/style.rgs"); // TODO: ~/.config/tinyball/style.rgs

    // main loop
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

        DrawTexture(logo, 200, 200, WHITE);

        EndDrawing();
    }
    CloseWindow();

    UnloadTexture(logo);
    return 0;
}
