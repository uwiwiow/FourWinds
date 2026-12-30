//
// Created by uwiwiow on 12/17/26.
//

#ifndef FOURWINDS_RENDERER_H
#define FOURWINDS_RENDERER_H

#include "game.h"
#include "assets/font.h"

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

    Font font;

    bool numbersDirty;
    bool linesDirty;
} Renderer;

static const Color colors[5] = {WHITE,                                 // None
                        {.r = 0x0D, .g = 0x98, .b = 0xBA, .a = 0xff},  // Incomplete
                        {.r = 0x0e, .g = 0x32, .b = 0x8c, .a = 0xff},  // Complete #0e328c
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
