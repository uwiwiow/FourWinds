//
// Created by uwiwiow on 12/17/26.
//

#include "game.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define _i (int)

int gameInit(Game *game, int size) {

    game->size = size;
    game->cells = calloc(size * size, sizeof(Cell));

    for (int i = 0; i < game->size*game->size; i++) {
        game->cells[i].type = CELL_VOID;
        game->cells[i].number.total = 0;
    }

    return game->cells == nullptr; // return 0
}

int gameInitLoad(Game *game, char *filename) {

    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Could not open the file");
        return 1;
    }
    char line[16];

    fgets(line, sizeof(line), fp);
    line[strcspn(line, "\r\n")] = '\0';
    char *token = strtok(line, ",");

    int size = _i strtol(token, nullptr, 10);

    game->size = size;
    game->cells = calloc(size * size, sizeof(Cell));

    fgets(line, sizeof(line), fp);
    line[strcspn(line, "\r\n")] = '\0';
    token = strtok(line, ",");
    int pos = _i strtol(token, nullptr, 10);
    token = strtok(nullptr, ",");
    int total = _i strtol(token, nullptr, 10);

    for (int i = 0; i < game->size*game->size; i++) {
        if (pos < i ) {
            if (fgets(line, sizeof(line), fp)) {
                line[strcspn(line, "\r\n")] = '\0';
                token = strtok(line, ",");
                pos = _i strtol(token, nullptr, 10);
                token = strtok(nullptr, ",");
                total = _i strtol(token, nullptr, 10);
            }
        }

        if (pos == i ) {

            game->cells[pos].type = CELL_NUMBER;
            game->cells[pos].number.total = total;
            continue;
        }

        game->cells[i ].type = CELL_VOID;
        game->cells[i ].line.rope = 0;
    }

    fclose(fp);

    return game->cells == nullptr; // return 0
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

Cell *gameGetCellIndex(Game *game, int i) {
    if (i < 0 || i >= game->size * game->size)
        return nullptr;

    return &game->cells[i];
}

int gameCountNumberLines(Game *game, int x, int y) {
    int dirRow[] = {-1, 0, 1, 0};
    int dirCol[] = { 0, 1, 0, -1};
    int bit[] =    { S, W, N, E};
    int total = 0;
    for (int d = 0; d < 4; d++) {
        int cx = x + dirCol[d], cy = y + dirRow[d];
        Cell *cell;
        while (((cell = gameGetCell(game, cx, cy)))
            && cell->type == CELL_LINE
            && cell->line.rope & bit[d]) {
            cx += dirCol[d];
            cy += dirRow[d];
            total++;
            if (!(cell->line.rope ^ bit[d]))
                break;
        }
    }
    return total;
}

int getDirection(int x1, int y1, int x2, int y2) {
    if (x1 == x2) {
        if (y2 > y1) return S;
        if (y2 < y1) return N;
    }

    if (y1 == y2) {
        if (x2 > x1) return E;
        if (x2 < x1) return W;
    }

    return 0;
}

void gameConnectLine(Game *game, int x1, int y1, int x2, int y2) {
    if (x1 < 0 || y1 < 0 ||
    x1 >= game->size || y1 >= game->size)
        return;
    if (x2 < 0 || y2 < 0 ||
    x2 >= game->size || y2 >= game->size)
        return;

    int step = 0, count = 0, d = getDirection(x1, y1, x2, y2), l = 0;

    switch (d) {
        case N:
            step = -game->size;
            count = y2 - y1;
            l = N + S;
            break;
        case S:
            step = game->size;
            count = y2 - y1;
            l = N + S;
            break;
        case E:
            step = 1;
            count = x2 - x1;
            l = E + W;
            break;
        case W:
            step = -1;
            count = x2 - x1;
            l = E + W;
            break;
        default:
    }

    Cell *sourceCell = gameGetCell(game, x1, y1);

    for (int i  = y1 * game->size + x1 + (sourceCell->type == CELL_NUMBER ? step : 0);
             i != y1 * game->size + x1 + count * abs(step) + step;
             i += step) {

        Cell *c = gameGetCellIndex(game, i);

        if (c == nullptr || c->type == CELL_NUMBER) return;

        int tmp = c->line.rope;
        c->line.rope = l;
        if (c == sourceCell && !(tmp & l))
            c->line.rope = d;
        if (i + step == y1 * game->size + x1 + count * abs(step) + step && !(tmp & l))
            c->line.rope = l - d;

        c->type = CELL_LINE;


    }
}

void gameDeleteLine(Game *game, int x1, int y1, int x2, int y2) {
    if (x1 < 0 || y1 < 0 ||
    x1 >= game->size || y1 >= game->size)
        return;
    if (x2 < 0 || y2 < 0 ||
    x2 >= game->size || y2 >= game->size)
        return;

    int step = 0, count = 0, d = getDirection(x1, y1, x2, y2);

    switch (d) {
        case N:
            step = -game->size;
            count = y2 - y1;
            break;
        case S:
            step = game->size;
            count = y2 - y1;
            break;
        case E:
            step = 1;
            count = x2 - x1;
            break;
        case W:
            step = -1;
            count = x2 - x1;
            break;
        default:
    }

    Cell *sourceCell = gameGetCell(game, x1, y1);

    int i  = y1 * game->size + x1 + (sourceCell->type == CELL_NUMBER ? step : 0);
    do {
        Cell *c = gameGetCellIndex(game, i);

        if (c == nullptr) return;

        if (c->type == CELL_NUMBER) {
            i += step;
            continue;
        }

        c->line.rope = 0;
        c->type = CELL_VOID;
        i += step;
    } while (i != y1 * game->size + x1 + count * abs(step) + step);

}

void gameSetCellNumber(Game *game, int x1, int y1, int x2, int y2) {
    if (x1 < 0 || y1 < 0 ||
x1 >= game->size || y1 >= game->size)
        return;
    if (x2 < 0 || y2 < 0 ||
    x2 >= game->size || y2 >= game->size)
        return;

    Cell *cell = gameGetCell(game, x1, y1);
    if (cell == nullptr) return;

    cell->type = CELL_NUMBER;
    cell->number.total = gameCountNumberLines(game, x1, y1);

}

void gameSetCellVoid(Game *game, int x1, int y1, int x2, int y2) {
    if (x1 < 0 || y1 < 0 ||
x1 >= game->size || y1 >= game->size)
        return;
    if (x2 < 0 || y2 < 0 ||
    x2 >= game->size || y2 >= game->size)
        return;

    Cell *cell = gameGetCell(game, x1, y1);
    if (cell == nullptr) return;

    cell->type = CELL_VOID;
    cell->number.total = 0;

}

void gameFunction(Game *game, int x1, int y1, int x2, int y2, void (*function)(Game*, int, int, int, int)) {
    function(game, x1, y1, x2, y2);
}