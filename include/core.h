#ifndef CORE_H
#define CORE_H

typedef struct {int x; int y;} iVector2;
typedef struct {int x; int y; int width; int height;} iRectangle;
typedef Color Pixel; // may be changed easily in the future

#define INITIAL_SCREEN_WIDTH 1200
#define INITIAL_SCREEN_HEIGHT 800

extern iVector2 trackSize;
extern iRectangle canvas;
extern Vector2 scale;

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
extern int penSize;
extern Pixel penColor;
extern enum State curState;
extern enum Tool curTool;
extern enum Selection selection;

int GetMouseOnCanvasX(void);
int GetMouseOnCanvasY(void);

// draw
void DrawPixels(Pixel track[trackSize.x][trackSize.y]);
void ResizeDrawnCanvas(int screenWidth, int screenHeight);

// track
void ClearTrack(Pixel track[trackSize.x][trackSize.y]);
void SetPixel(Pixel track[trackSize.x][trackSize.y], Pixel color);
void DrawLineThroughSelection(Pixel track[trackSize.x][trackSize.y]);
void DrawRectangleThroughSelection(Pixel track[trackSize.x][trackSize.y]);
void BucketFill(Pixel track[trackSize.x][trackSize.y]);
void ReplaceColor(Pixel track[trackSize.x][trackSize.y]);

// input
void GetInputKeyboard(Pixel track[trackSize.x][trackSize.y]);
void GetInputMouse(Pixel track[trackSize.x][trackSize.y]);

// File IO
extern char filename[256];
void ExportTrack(Pixel track[trackSize.x][trackSize.y]);
void ImportTrack(Pixel track[trackSize.x][trackSize.y], char* filename);

#endif // !CORE_H
