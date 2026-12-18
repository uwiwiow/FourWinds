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
            switch (gameGetCell(game, x, y)->type) {
                case CELL_VOID:
                case CELL_LINE:
                    continue;
                case CELL_NUMBER:
                    ImageDrawRectangle(image,
                        _i layout.position.x + x* _i layout.cellLength,
                        _i layout.position.y + y* _i layout.cellLength,
                        _i layout.cellLength, _i layout.cellLength,
                        colors[gameGetCell(game, x, y)->number.state]);
                    ImageDrawText(image,
                        TextFormat("%d", gameGetCell(game, x, y)->number.total),
                        _i layout.cellLength / 2 - MeasureText(TextFormat("%d", gameGetCell(game, x, y)->number.total), _i layout.cellLength / 2) / 2 + x * _i layout.cellLength,
                        _i layout.cellLength / 4 + y * _i layout.cellLength,
                        _i layout.cellLength / 2,
                        BLACK);
                default:
            }
        }
    }
}

static void updateNumbers(Renderer *renderer, const Game *game, TableLayout layout) {
    ImageClearBackground(&renderer->numberImage, BLANK);

    drawNumbers(game, layout, &renderer->numberImage);

    UpdateTexture(renderer->numberTexture, renderer->numberImage.data);
}

static void drawLines(Game *game, TableLayout layout, Image *image) {
    for (int y = 0; y < game->size; y++) {
        for (int x = 0; x < game->size; x++) {
            switch (gameGetCell(game, x, y)->type) {
                case CELL_VOID:
                case CELL_NUMBER:
                    continue;
                case CELL_LINE:
                    // todo
                default:
            }
        }
    }
}

static void updateLines(Renderer *renderer, const Game *game, TableLayout layout) {
    ImageClearBackground(&renderer->lineImage, BLANK);

    drawLines(game, layout, &renderer->lineImage);

    UpdateTexture(renderer->lineTexture, renderer->lineImage.data);
}

void rendererInit(Renderer *renderer, const Game *game, TableLayout layout) {
    const int width = _i layout.cellLength * game->size;
    const int height = _i layout.cellLength * game->size;

    renderer->gridImage = GenImageColor(width, height, colors[CELL_VOID]);
    renderer->numberImage = GenImageColor(width, height, BLANK);
    renderer->lineImage = GenImageColor(width, height, BLANK);

    drawGrid(game, layout, &renderer->gridImage);

    renderer->gridTexture = LoadTextureFromImage(renderer->gridImage);
    renderer->numberTexture = LoadTextureFromImage(renderer->numberImage);
    renderer->lineTexture = LoadTextureFromImage(renderer->lineImage);

    renderer->numbersDirty = true;
    renderer->linesDirty = true;
}

void rendererDraw(Renderer *renderer, const Game *game, TableLayout layout) {
    if (renderer->numbersDirty) {
        updateNumbers(renderer, game, layout);
        renderer->numbersDirty = false;
    }

    if (renderer->linesDirty) {
        updateLines(renderer, game, layout);
        renderer->linesDirty = false;
    }

    DrawTextureV(renderer->gridTexture, layout.position, WHITE);
    DrawTextureV(renderer->numberTexture, layout.position, WHITE);
    DrawTextureV(renderer->lineTexture, layout.position, WHITE);
}

void rendererDestroy(Renderer *renderer) {
    UnloadImage(renderer->gridImage);
    UnloadImage(renderer->numberImage);
    UnloadImage(renderer->lineImage);

    UnloadTexture(renderer->gridTexture);
    UnloadTexture(renderer->numberTexture);
    UnloadTexture(renderer->lineTexture);
}