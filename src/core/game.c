//
// Created by uwiwiow on 12/17/26.
//

#include "game.h"
#include <stdlib.h>

bool gameInit(Game *game, int size) {
    game->size = size;
    game->cells = calloc(size * size, sizeof(Cell));

    return game->cells != nullptr;
}

void gameDestroy(Game *game) {
    free(game->cells);
    game->cells = nullptr;
    game->size = 0;
}

Cell *gameGetCell(Game *game, int x, int y) {
    if (x < 0 || y < 0 ||
        x >= game->size || y >= game->size)
        return nullptr;

    return &game->cells[y * game->size + x];
}