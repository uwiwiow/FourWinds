//
// Created by uwiwiow on 12/17/26.
//

#include "renderer.h"

#define _i (int)
#define _f (float)

static void drawGrid(Game *game, TableLayout layout, Image *image) {
    const int width = _i layout.cellLength * game->size;
    const int height = _i layout.cellLength * game->size;

    for (int x = 1; x < game->size; x++) { ImageDrawLineV(image, (Vector2){.x = _f x * layout.cellLength + layout.position.x, .y = layout.position.y}, (Vector2){.x = _f x * layout.cellLength + layout.position.x, .y = layout.position.y + _f width}, LIGHTGRAY); }
    for (int y = 1; y < game->size; y++) { ImageDrawLineV(image, (Vector2){.x = layout.position.x, .y = _f y * layout.cellLength + layout.position.y}, (Vector2){.x = layout.position.x + _f height, .y = _f y * layout.cellLength + layout.position.y}, LIGHTGRAY); }

}

static void drawNumbers(Game *game, TableLayout layout, Image *image) {
    for (int y = 0; y < game->size; y++) {
        for (int x = 0; x < game->size; x++) {
            const Cell c = *gameGetCell(game, x, y);
            switch (c.type) {
                case CELL_VOID:
                case CELL_LINE:
                    continue;
                case CELL_NUMBER:
                    ImageDrawRectangle(image,
                        _i layout.position.x + x* _i layout.cellLength,
                        _i layout.position.y + y* _i layout.cellLength,
                        _i layout.cellLength, _i layout.cellLength,
                        colors[c.number.total == c.number.current? COLOR_NUMBER_COMPLETE: (c.number.current > c.number.total ? COLOR_NUMBER_WRONG : COLOR_NUMBER_INCOMPLETE)]);
                    ImageDrawText(image,
                        TextFormat("%d", gameGetCell(game, x, y)->number.total),
                        _i layout.cellLength / 2 - MeasureText(TextFormat("%d", gameGetCell(game, x, y)->number.total), _i layout.cellLength / 2) / 2 + x * _i layout.cellLength,
                        _i layout.cellLength / 4 + y * _i layout.cellLength,
                        _i layout.cellLength / 2,
                        BLACK);
                    ImageDrawText(image,
                        TextFormat("%d", gameGetCell(game, x, y)->number.current),
                        _i layout.cellLength / 6 - MeasureText(TextFormat("%d", gameGetCell(game, x, y)->number.total), _i layout.cellLength / 4) / 2 + x * _i layout.cellLength,
                        _i layout.cellLength / 10 + y * _i layout.cellLength,
                        _i layout.cellLength / 4,
                        BLACK);
                default:
            }
        }
    }
}

static void updateNumbers(Renderer *renderer, Game *game, TableLayout layout) {
    ImageClearBackground(&renderer->numberImage, BLANK);

    drawNumbers(game, layout, &renderer->numberImage);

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
                    if (x == c.line.source.x && y == c.line.source.y) {
                        // this is an error
                        return;
                    }
                    if (x == c.line.source.x) {
                        x4 = x3;
                        y4 = y3 + (c.line.source.y > y ? l : -l);
                    }
                    if (y == c.line.source.y) {
                        x4 = x3 + (c.line.source.x > x ? l : -l);
                        y4 = y3;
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

    DrawTextureV(renderer->lineTexture, layout.position, WHITE);
    DrawTextureV(renderer->numberTexture, layout.position, WHITE);
    DrawTextureV(renderer->gridTexture, layout.position, WHITE);
}

void rendererDestroy(Renderer *renderer) {
    UnloadImage(renderer->gridImage);
    UnloadImage(renderer->numberImage);
    UnloadImage(renderer->lineImage);

    UnloadTexture(renderer->gridTexture);
    UnloadTexture(renderer->numberTexture);
    UnloadTexture(renderer->lineTexture);
}