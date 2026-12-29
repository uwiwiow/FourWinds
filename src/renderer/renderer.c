//
// Created by uwiwiow on 12/17/26.
//

#include "renderer.h"

#define _i (int)
#define _f (float)

static void drawGrid(Game *game, TableLayout layout, Image *image) {
    const int width = _i layout.cellLength * game->size;
    const int height = _i layout.cellLength * game->size;

    for (int x = 1; x < game->size; x++) { ImageDrawLineV(image, (Vector2){.x = _f x * layout.cellLength + 0.0f, .y = 0.0f}, (Vector2){.x = _f x * layout.cellLength + 0.0f, .y = 0.0f + _f width}, GetColor(0xB3B3B3FF)); }
    for (int y = 1; y < game->size; y++) { ImageDrawLineV(image, (Vector2){.x = 0.0f, .y = _f y * layout.cellLength + 0.0f}, (Vector2){.x = 0.0f + _f height, .y = _f y * layout.cellLength + 0.0f}, GetColor(0xB3B3B3FF)); }

    ImageDrawRectangleLines(image, 0, 0, width, height, GetColor(0xB3B3B3FF));

}

static void drawNumbers(Game *game, TableLayout layout, Image *image, Font font) {
    for (int y = 0; y < game->size; y++) {
        for (int x = 0; x < game->size; x++) {
            const Cell c = *gameGetCell(game, x, y);
            switch (c.type) {
                case CELL_VOID:
                case CELL_LINE:
                    continue;
                case CELL_NUMBER:

                    int current = gameCountNumberLines(game, x, y);

                    ImageDrawRectangleV(image,
                        (Vector2) {
                            .x = _f x* layout.cellLength + 1.0f,
                            .y = _f y* layout.cellLength + 1.0f},
                        (Vector2) {
                            .x = layout.cellLength - 1.0f,
                            .y = layout.cellLength - 1.0f},
                        colors[c.number.total == current? COLOR_NUMBER_COMPLETE: (current > c.number.total ? COLOR_NUMBER_WRONG : COLOR_NUMBER_INCOMPLETE)]);

                    const char* textTotal = TextFormat("%d", c.number.total);
                    float fontSize = layout.cellLength / 2;
                    ImageDrawTextEx(
                        image,
                        font,
                        textTotal,
                        (Vector2) {
                            .x = layout.cellLength / 2 - MeasureTextEx(font, textTotal, fontSize, 1.0f).x / 2 + _f x * layout.cellLength ,
                            .y = layout.cellLength / 4 + _f y * layout.cellLength},
                        fontSize,
                        1.0f,
                        WHITE);

                    const char* textCurrent = TextFormat("%d", current);
                    fontSize = layout.cellLength / 4;
                    ImageDrawTextEx(image,
                        font,
                        textCurrent,
                        (Vector2) {
                            .x = layout.cellLength / 6 - MeasureTextEx(font, textCurrent, fontSize, 1.0f).x / 2 + _f x * layout.cellLength ,
                            .y = layout.cellLength / 10 + _f y * layout.cellLength},
                        fontSize,
                        1.0f,
                        GRAY);
                default:
            }
        }
    }
}

static void updateNumbers(Renderer *renderer, Game *game, TableLayout layout) {
    ImageClearBackground(&renderer->numberImage, BLANK);

    drawNumbers(game, layout, &renderer->numberImage, renderer->font);

    UpdateTexture(renderer->numberTexture, renderer->numberImage.data);
}
// todo add option to color lines only from one source, using ctrl or smth
static void drawLines(Game *game, TableLayout layout, Image *image) {
    for (int y = 0; y < game->size; y++) {
        for (int x = 0; x < game->size; x++) {
            const Cell c = *gameGetCell(game, x, y);
            switch (c.type) {
                case CELL_VOID:
                case CELL_NUMBER:
                    continue;
                case CELL_LINE:

                    /*
                     * x1 , y1 = cell x , y                                                 (not render cords, grid coords)
                     * x2 , y2 = cell line source x , y                                     (not render cords, grid coords)
                     * x3 , y3 = start draw x , y -> center of the cell                     (render coords)
                     * x4 , y4 = end draw   x , y -> borders the next cell towards source   (render coords)
                     */

                    const float l = layout.cellLength;
                    float x3 = _f x * l + l / 2;
                    float y3 = _f y * l + l / 2;
                    float x4 = 0, y4 = 0;

                    for (int bit = 1; bit <= 8; bit <<= 1) {
                        switch (c.line.rope & bit) {
                            case N:
                                y4 = y3;
                                y3 = _f y * l;
                                x4 = x3;
                                break;
                            case S:
                                y4 = _f y * l + l;
                                x4 = x3;
                                break;
                            case E:
                                x4 = x3;
                                x3 = _f x * l + l;
                                y4 = y3;
                                break;
                            case W:
                                x4 = _f x * l;
                                y4 = y3;
                                break;
                        }
                    }

                    ImageDrawLineEx(
                        image,
                        (Vector2){.x = x3, .y = y3},
                        (Vector2){.x = x4, .y = y4},
                        8,
                        BLACK);
                default:
            }
        }
    }
}

static void updateLines(Renderer *renderer, Game *game, TableLayout layout) {
    ImageClearBackground(&renderer->lineImage, BLANK);

    drawLines(game, layout, &renderer->lineImage);

    UpdateTexture(renderer->lineTexture, renderer->lineImage.data);
}

void rendererInit(Renderer *renderer, Game *game, TableLayout layout) {

    Font font = LoadFont("assets/fonts/BackgroundeseHD-Regular.ttf");
    if (IsFontValid(font)) renderer->font = font;
    else renderer->font = GetFontDefault();

    const int width = _i layout.cellLength * game->size;
    const int height = _i layout.cellLength * game->size;

    renderer->gridImage = GenImageColor(width, height, BLANK);
    renderer->numberImage = GenImageColor(width, height, BLANK);
    renderer->lineImage = GenImageColor(width, height, BLANK);

    drawGrid(game, layout, &renderer->gridImage);

    renderer->gridTexture = LoadTextureFromImage(renderer->gridImage);
    renderer->numberTexture = LoadTextureFromImage(renderer->numberImage);
    renderer->lineTexture = LoadTextureFromImage(renderer->lineImage);

    renderer->numbersDirty = true;
    renderer->linesDirty = true;
}

void rendererDraw(Renderer *renderer, Game *game, TableLayout layout) {
    if (renderer->numbersDirty) {
        updateNumbers(renderer, game, layout);
        renderer->numbersDirty = false;
    }

    if (renderer->linesDirty) {
        updateLines(renderer, game, layout);
        renderer->linesDirty = false;
    }

    DrawTextureV(renderer->gridTexture, layout.position, WHITE);
    DrawTextureV(renderer->lineTexture, layout.position, WHITE);
    DrawTextureV(renderer->numberTexture, layout.position, WHITE);
}

void rendererDestroy(Renderer *renderer) {
    UnloadImage(renderer->gridImage);
    UnloadImage(renderer->numberImage);
    UnloadImage(renderer->lineImage);

    UnloadTexture(renderer->gridTexture);
    UnloadTexture(renderer->numberTexture);
    UnloadTexture(renderer->lineTexture);

    UnloadFont(renderer->font);
}