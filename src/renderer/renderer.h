//
// Created by uwiwiow on 12/17/26.
//

#ifndef FOURWINDS_RENDERER_H
#define FOURWINDS_RENDERER_H

#include "game.h"
#include <raylib.h>

typedef struct {
    Vector2 position;
    float cellLength;
} TableLayout;

typedef struct {
    Image gridImage;
    Image numberImage;
    Image lineImage;

    Texture2D gridTexture;
    Texture2D numberTexture;
    Texture2D lineTexture;

    bool numbersDirty;
    bool linesDirty;
} Renderer;

static const Color colors[5] = {{.r = 233, .g = 241, .b = 245, .a = 0xff}, // None
                        {.r = 199, .g = 210, .b = 242, .a = 0xff},  // Incomplete
                        {.r = 103, .g = 126, .b = 194, .a = 0xff},  // Complete
                        {.r = 194, .g = 103, .b = 103, .a = 0xff},  // Wrong
                        {.r = 103, .g = 194, .b = 121, .a = 0xff}}; // Right

enum {
    COLOR_NONE,
    COLOR_NUMBER_INCOMPLETE,
    COLOR_NUMBER_COMPLETE,
    COLOR_NUMBER_WRONG,
    COLOR_NUMBER_WIN
};

void rendererInit(Renderer *renderer, Game *game, TableLayout layout);
void rendererDraw(Renderer *renderer, Game *game, TableLayout layout);
void rendererDestroy(Renderer *renderer);

#endif //FOURWINDS_RENDERER_H
