// TinyBall core v0.12
// Last Updated: 2026-12-09

#include <raylib.h>
#define RAYGUI_IMPLEMENTATION
#include "../include/raygui.h"
#include <string.h>
#include <stdio.h>
#include <math.h>

typedef struct {int x; int y;} iVector2;
typedef struct {int x; int y; int width; int height;} iRectangle;
typedef Color Pixel; // may be changed easily in the future

#define INITIAL_SCREEN_WIDTH 1200
#define INITIAL_SCREEN_HEIGHT 800

iVector2 trackSize = (iVector2) {60, 40};
iRectangle canvas = (iRectangle) {
    0, 0,
    INITIAL_SCREEN_WIDTH,
    INITIAL_SCREEN_HEIGHT
};
Vector2 scale = (Vector2) {1.0, 1.0};

enum State {DRAWING, COLOR_PICKER, TOOLS_MENU, CHOOSE_FILENAME, MAIN_MENU};
enum Tool {PEN, LINE, RECTANGLE, BUCKET, PICKER, SELECT, REPLACE, NAVIGATE};
enum Key {
    K_FULLSCREEN = 'f',
    K_INC = '+',
    K_DEC = '-',
    K_CLEAR = 'C',
    K_COLOR = 'w',
    K_SAVE = 'S',
    K_RESET_NAV = 'R',

    K_PEN = 'p',
    K_LINE = 'l',
    K_RECTANGLE = 'r', // TODO
    K_BUCKET = 'b',
    K_PICKER = 'v',
    K_SELECT = 's', // TODO
    K_REPLACE = 'B',

    K_NAVIGATE = 'h',
};
enum Selection {NOT_SELECTING, SELECTION_START, SELECTING, SELECTION_ENDED};

// pen
int penSize = 2;
Pixel penColor = RAYWHITE;
enum State curState = DRAWING;
enum Tool curTool = PEN;

int selection = NOT_SELECTING;
iVector2 selectionStartPos;
iVector2 selectionEndPos;

// file IO
char filename[256];
void ExportTrack(Pixel track[trackSize.x][trackSize.y]);
void ImportTrack(Pixel track[trackSize.x][trackSize.y], char* filename);

int GetMouseOnCanvasX(void)
{
    return (GetMouseX() - canvas.x) * trackSize.x / canvas.width;
}

int GetMouseOnCanvasY(void)
{
    return (GetMouseY() - canvas.y) * trackSize.y / canvas.height;
}


void ClearTrack(Pixel track[trackSize.x][trackSize.y])
{
    memset(track, 0,
           (size_t)trackSize.x*trackSize.y* sizeof track[0][0]);
}


void SetPixel(Pixel track[trackSize.x][trackSize.y], Pixel color)
{
    for (int x = 0; x < penSize; x++) {
        for (int y = 0; y < penSize; y++) {
            int drawX = GetMouseOnCanvasX() + x;
            int drawY = GetMouseOnCanvasY() + y;
            // check boundaries
            if (drawX >= trackSize.x || drawY >= trackSize.y) continue;
            if (drawX < 0 || drawY < 0) continue;
            // set pixel
            track[drawX][drawY] = color;
        }
    }
}


void BucketFill(Pixel track[trackSize.x][trackSize.y])
{
    int startX = GetMouseOnCanvasX();
    int startY = GetMouseOnCanvasY();
    Pixel originalColor = track[startX][startY];

    if (startX >= trackSize.x || startY >= trackSize.y) return;
    if (startX < 0 || startY < 0) return;

    iVector2 stack[trackSize.x * trackSize.y];
    int top = 0;
    stack[top++] = (iVector2) {startX, startY};

    while (top) {
        iVector2 cur = stack[--top];

        if (cur.x < 0 || cur.y < 0 || 
            cur.x >= trackSize.x ||
            cur.y >= trackSize.y) continue;

        Pixel curColor = track[cur.x][cur.y];
        if (
            curColor.r != originalColor.r ||
            curColor.g != originalColor.g ||
            curColor.b != originalColor.b ||
            curColor.a != originalColor.a
        ) continue;

        track[cur.x][cur.y] = penColor; // set pixel

        if (top + 4 >= trackSize.x * trackSize.y) break;
        // sort of recurion by pushing other positions to the stack
        stack[top++] = (iVector2) {cur.x + 1, cur.y};
        stack[top++] = (iVector2) {cur.x - 1, cur.y};
        stack[top++] = (iVector2) {cur.x, cur.y + 1};
        stack[top++] = (iVector2) {cur.x, cur.y - 1};
    }
}

void ReplaceColor(Pixel track[trackSize.x][trackSize.y])
{
    int startX = GetMouseOnCanvasX();
    int startY = GetMouseOnCanvasY();
    Pixel originalColor = track[startX][startY];

    for (int x = 0; x < trackSize.x; x++) {
        for (int y = 0; y < trackSize.y; y++) {
            if (
                track[x][y].r == originalColor.r &&
                track[x][y].g == originalColor.g &&
                track[x][y].b == originalColor.b &&
                track[x][y].a == originalColor.a
            ) track[x][y] = penColor;
        }
    }
}


int _abs(int n) { return ((n > 0) ? n : (n * (-1))); }

void DrawLineThroughSelection(Pixel track[trackSize.x][trackSize.y])
{
    int dx = selectionEndPos.x - selectionStartPos.x;
    int dy = selectionEndPos.y - selectionStartPos.y;

    int len = _abs(dx) > _abs(dy) ? _abs(dx) : _abs(dy);
    if (!len) len++; // make sure points are drawn too

    for (int i = 0; i < len; i++) {
        int x = selectionStartPos.x + (int) lroundf( (float) dx * i / len);
        int y = selectionStartPos.y + (int) lroundf( (float) dy * i / len);

        for (int px = 0; px < penSize; px++) {
            for (int py = 0; py < penSize; py++) {
                int drawX = x + px;
                int drawY = y + py;
                // check boundaries
                if (drawX >= trackSize.x || drawY >= trackSize.y) continue;
                if (drawX < 0 || drawY < 0) continue;
                // set pixel
                track[drawX][drawY] = penColor;
            }
        }
    }
}


void DrawRectangleThroughSelection(Pixel track[trackSize.x][trackSize.y])
{
    int dx = selectionEndPos.x - selectionStartPos.x;
    int dy = selectionEndPos.y - selectionStartPos.y;

    for (int x = 0; x < dx; x++) {
        for (int y = 0; y < dy; y++) {
            // i iterated the following line 20 times and it works now >:]
            // TODO: make it work with negative rectangles too
            if ( (x && x != dx-1)&& (y && y != dy-1) ) continue;

            for (int px = 0; px < penSize; px++) {
                for (int py = 0; py < penSize; py++) {
                    int drawX = selectionStartPos.x + x + px;
                    int drawY = selectionStartPos.y + y + py;
                    // check boundaries
                    if (drawX >= trackSize.x || drawY >= trackSize.y) continue;
                    if (drawX < 0 || drawY < 0) continue;
                    // set pixel
                    track[drawX][drawY] = penColor;
                }
            }
        }
    }
}



void GetInputKeyboard(Pixel track[trackSize.x][trackSize.y])
{
    switch (GetCharPressed()) {
        case K_FULLSCREEN: ToggleFullscreen(); break;
        case K_CLEAR: ClearTrack(track); break;
        case K_INC: penSize++; break;
        case K_DEC: penSize--; break;
        case K_COLOR:
            if (curState == COLOR_PICKER)
                curState = DRAWING;
            else {
                curState = COLOR_PICKER;
                // GuiColorPicker() doesn't support empty colors
                if (!penColor.r && !penColor.g && !penColor.b && !penColor.a)
                    penColor = RAYWHITE; 
            }
            break;
        case K_SAVE: ExportTrack(track); break;
        case K_RESET_NAV:
            canvas.x = 0; canvas.y = 0;
            scale.x = 1; scale.y = 1;
            break;

        case K_PEN: curTool = PEN; break;
        case K_LINE:
            curTool = LINE;
            selection = SELECTION_START;
            break;
        case K_RECTANGLE:
            curTool = RECTANGLE;
            selection = SELECTION_START;
            break;
        case K_BUCKET: curTool = BUCKET; break;
        case K_PICKER: curTool = PICKER; break;
        case K_SELECT: curTool = SELECT; break;
        case K_REPLACE: curTool = REPLACE; break;

        case K_NAVIGATE:
            if (curTool == NAVIGATE) curTool = PEN;
            else curTool = NAVIGATE;
            break;
    }
    if (!penSize) penSize++;
}


void GetInputMouse(Pixel track[trackSize.x][trackSize.y])
{
    if (curState != DRAWING)
        goto CostantMouseInput; // cry about it

    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
        if (curTool != NAVIGATE) SetPixel(track, GetColor(0));

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        switch (curTool) {
            case PEN: SetPixel(track, penColor); break;
            case LINE:
            case RECTANGLE:
                if (selection == SELECTION_ENDED)
                    selection = SELECTION_START;
                if (selection == SELECTION_START) {
                    selectionStartPos = (iVector2) {
                        GetMouseOnCanvasX(),
                        GetMouseOnCanvasY()
                    };
                }

                selection = SELECTING;
                if (selection == SELECTING) {
                    selectionEndPos = (iVector2) {
                        GetMouseOnCanvasX(),
                        GetMouseOnCanvasY()
                    };
                }
                break;
            case BUCKET: BucketFill(track); break;
            case PICKER:
                if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                    penColor = track[GetMouseOnCanvasX()][GetMouseOnCanvasY()];
                }
                break;
            case SELECT:
                break;
            case REPLACE: ReplaceColor(track); break;

            case NAVIGATE: {
                Vector2 move = GetMouseDelta();
                canvas.x += move.x;
                canvas.y += move.y;
                } break;
        }
    } else {
        switch (curTool) {
            case LINE:
                if (selection == SELECTING) {
                    DrawLineThroughSelection(track);
                    selection = SELECTION_ENDED;
                }
                break;
            case RECTANGLE:
                if (selection == SELECTING) {
                    DrawRectangleThroughSelection(track);
                    selection = SELECTION_ENDED;
                }
        }
    }

    CostantMouseInput:

    if (IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)) {
        Vector2 move = GetMouseDelta();
        canvas.x += move.x;
        canvas.y += move.y;
    }
    /* scale */ {
        float wheel = GetMouseWheelMove();
        scale.x += 0.1 * wheel;
        scale.y += 0.1 * wheel;
        // center the camera
        if (scale.x < 0.02) scale = (Vector2) {0.02, 0.02};
        else {
            canvas.x -= 50 * wheel;
            canvas.y -= 50 * wheel;
        }
    }
}



// ACTUAL DRAWING

void DrawPixels(Pixel track[trackSize.x][trackSize.y])
{
    for (int x = 0; x < trackSize.x; x++) {
        for (int y = 0; y < trackSize.y; y++) {
            // make grid
            Pixel color = track[x][y];
            if (!(color.r || color.g || color.b || color.a)) {
                if ((x + y + 1 ) % 2)
                     color = GetColor(0x2F2F2FFF);
                else color = GetColor(0x1F1F1FFF);
            }
            // draw
            DrawRectangle(
                x * canvas.width / trackSize.x + canvas.x,      //posX
                y * canvas.height / trackSize.y + canvas.y,     //posY
                canvas.width / trackSize.x + 1,                 //width
                canvas.height / trackSize.y + 1,                //height
                color                                           //color
            );
        }
    }
}


void ResizeDrawnCanvas(int screenWidth, int screenHeight)
{
    canvas.width = screenWidth;
    canvas.height = screenHeight;

    // we gotta use proportions down here
    if (canvas.width/trackSize.x > canvas.height/trackSize.y) {
        canvas.width = (trackSize.x * canvas.height) / trackSize.y;
    } else {
        canvas.height = (trackSize.y * canvas.width) / trackSize.x;
    }

    // finally, scale
    canvas.width *= scale.x;
    canvas.height *= scale.y;
}


// FILE IO

void ExportTrack(Pixel track[trackSize.x][trackSize.y])
{
    // apparently, track[x][y] is the wrong order, should have been track[y][x] From The Start
    // so now we gotta reformat it first:
    Pixel inverse[trackSize.y][trackSize.x];
    for (int y = 0; y < trackSize.y; y++) {
        for (int x = 0; x < trackSize.x; x++) {
            inverse[y][x] = track[x][y];
        }
    }
    // check for filename's not empty
    if (!filename[0]) {
        curState = CHOOSE_FILENAME;
        return;
    }
    // then export is straightfoward:
    Image img = {
        .data = inverse,
        .width = trackSize.x,
        .height = trackSize.y,
        .mipmaps = 1,
        .format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
    };
    if (!ExportImage(img, filename))
        TraceLog(LOG_ERROR, "Could not export drawing");
}

void ImportTrack(Pixel track[trackSize.x][trackSize.y], char* filename)
{
    // FIXME: MAKE SAFE

    Image img = LoadImage(filename);
    if (!img.data || img.width <= 0 || img.height <= 0) return;

    trackSize.x = img.width;
    trackSize.y = img.height;

    Pixel data[trackSize.x * trackSize.y];
    memcpy(data, img.data, (size_t)(trackSize.x * trackSize.y) * sizeof(Pixel));

    // convert 1d data into 2d
    int idx = 0;
    for (int y = 0; y < trackSize.y; y++) {
        for (int x = 0; x < trackSize.x; x++) {
            track[x][y] = data[idx++];
        }
    }

    UnloadImage(img);
}
