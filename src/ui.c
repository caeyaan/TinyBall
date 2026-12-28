// TinyBall  base + some ui and neat stuff

#include <raylib.h>
#include "../include/raygui.h"
#include "../include/core.h"
#include <string.h>

#define MAX_TOOL_SZ 4096
int uiY;

typedef struct {
    unsigned char downRaw[MAX_TOOL_SZ];
    unsigned char upRaw[MAX_TOOL_SZ];
    Texture2D down;
    Texture2D up;
} uiTool;
void LoadUiToolTexture(uiTool *src);


// raw assets
uiTool pen = {
    .downRaw = {
        #embed "../assets/textures/pen_down.png"
    }, .upRaw = {
        #embed "../assets/textures/pen_up.png"
    }};
uiTool bucket = {
    .downRaw = {
        #embed "../assets/textures/bucket_down.png"
    }, .upRaw = {
        #embed "../assets/textures/bucket_up.png"
    }};
uiTool picker = {
    .downRaw = {
        #embed "../assets/textures/picker_down.png"
    }, .upRaw = {
        #embed "../assets/textures/picker_up.png"
    }};

// small text engine
Font font;
int TextSize = 48;
Color TextColor = RAYWHITE;

void PrintText(char* text, Vector2 pos)
{
    DrawTextEx(font, text, pos, TextSize, 0, TextColor);
}


void DrawCanvasWithPreview(Pixel track[trackSize.x][trackSize.y])
{
    Pixel previewedTrack[trackSize.x][trackSize.y];

    for (int x = 0; x < trackSize.x; x++) {
        for (int y = 0; y < trackSize.y; y++) {
            previewedTrack[x][y] /* »»» */ = track[x][y]; // ← ._.
        }
    }

        switch (curTool) {
            case PEN:       SetPixel(previewedTrack, penColor);             break;
            case LINE:      DrawLineThroughSelection(previewedTrack);       break;
            case RECTANGLE: DrawRectangleThroughSelection(previewedTrack);  break;
            case REPLACE:   ReplaceColor(previewedTrack);                   break;
            case BUCKET:    SetPixel(previewedTrack, penColor);             break;
            case SELECT: break;
        }

    DrawPixels(previewedTrack); // :O
}



// Main entry point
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
    GuiLoadStyle("./assets/style.rgs");
    SetExitKey(KEY_NULL);

    // assets
    LoadUiToolTexture(&pen);
    LoadUiToolTexture(&bucket);
    LoadUiToolTexture(&picker);

    // icon
    Image icon; {
        unsigned char iconRaw[] = {
            #embed "../assets/logo smoll.png"
        };
        icon = LoadImageFromMemory(".png", iconRaw, MAX_TOOL_SZ);
    } SetWindowIcon(icon);

    // Load font
    {
        unsigned char ttfFontData[] = {
            #embed "../assets/GB font 2.1.ttf"
        };
        font = LoadFontFromMemory(".ttf", ttfFontData, sizeof(ttfFontData), 32, nullptr, 250);
        TextColor = GetColor(0x8caaeeFF);
    }

    // main loop
    while (!WindowShouldClose())
    {
        if (ContinousKeyboardInput)
            GetInputKeyboard(track);
        GetInputMouse(track);

        ResizeDrawnCanvas(GetScreenWidth(), GetScreenHeight());

        BeginDrawing();
        {
            ClearBackground(BLACK);
            DrawCanvasWithPreview(track);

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


            // draw ui
            if (curTool != NAVIGATE) {
            // NOTE: increase x by `80 + 10` for each tool texture
                int toolStartX = 40;
                uiY = GetScreenHeight() - 80 - toolStartX;
                int toolGap = 10;
                int toolX = toolStartX;

                if (curTool == PEN)
                    DrawTextureEx(pen.down, (Vector2){toolX,uiY}, 0.0, 5, WHITE);
                else
                    DrawTextureEx(pen.up, (Vector2){toolX,uiY}, 0.0, 5, WHITE);
                toolX += 80 + toolGap;
                if (curTool == BUCKET)
                    DrawTextureEx(bucket.down, (Vector2){toolX, uiY}, 0.0, 5, WHITE);
                else
                    DrawTextureEx(bucket.up, (Vector2){toolX, uiY}, 0.0, 5, WHITE);
                toolX += 80 + toolGap;

                if (curTool == PICKER)
                    DrawTextureEx(picker.down, (Vector2){toolX, uiY}, 0.0, 5, WHITE);
                else
                    DrawTextureEx(picker.up, (Vector2){toolX, uiY}, 0.0, 5, WHITE);
                toolX += 80 + toolGap;
                if (curTool == LINE)
                    DrawTextureEx(bucket.down, (Vector2){toolX, uiY}, 0.0, 5, WHITE);
                else
                    DrawTextureEx(bucket.up, (Vector2){toolX, uiY}, 0.0, 5, WHITE);
                toolX += 80 + toolGap;
                if (curTool == RECTANGLE)
                    DrawTextureEx(bucket.down, (Vector2){toolX, uiY}, 0.0, 5, WHITE);
                else
                    DrawTextureEx(bucket.up, (Vector2){toolX, uiY}, 0.0, 5, WHITE);
                toolX += 80 + toolGap;

                if (curTool == REPLACE)
                    DrawTextureEx(bucket.down, (Vector2){toolX, uiY}, 0.0, 5, WHITE);
                else
                    DrawTextureEx(bucket.up, (Vector2){toolX, uiY}, 0.0, 5, WHITE);
            }

            //PrintText("WELCOME TO TINYBALL UI!", (Vector2){324, uiY + 90});
        }
        EndDrawing();
    }

    // close
    UnloadTexture(pen.down);
    UnloadTexture(pen.up);
    UnloadTexture(bucket.down);
    UnloadTexture(bucket.up);
    
    UnloadImage(icon);

    CloseWindow();
    return 0;
}


void LoadUiToolTexture(uiTool *src)
{
    Image bufImage = LoadImageFromMemory(".png", src -> downRaw, MAX_TOOL_SZ);
    src -> down = LoadTextureFromImage(bufImage);
    UnloadImage(bufImage);

    bufImage = LoadImageFromMemory(".png", src -> upRaw, MAX_TOOL_SZ);
    src -> up = LoadTextureFromImage(bufImage);
    UnloadImage(bufImage);
}

