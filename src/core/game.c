//
// Created by uwiwiow on 12/17/26.
//

#include "game.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define _i (int)

int gameInit(Game *game, char *filename) {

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

    for (int y = 0; y < game->size; y++) {
        for (int x = 0; x < game->size; x++) {

            if (pos < y * game->size + x) {
                if (fgets(line, sizeof(line), fp)) {
                    line[strcspn(line, "\r\n")] = '\0';
                    token = strtok(line, ",");
                    pos = _i strtol(token, nullptr, 10);
                    token = strtok(nullptr, ",");
                    total = _i strtol(token, nullptr, 10);
                }
            }

            if (pos == y * game->size + x) {

                game->cells[pos].type = CELL_NUMBER;
                game->cells[pos].number.total = total;
                continue;
            }

            game->cells[y * game->size + x].type = CELL_VOID;
            game->cells[y * game->size + x].line.source.x = -1;
            game->cells[y * game->size + x].line.source.y = -1;
        }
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

bool gameConnectLine(Game *game, int x1, int y1, int x2, int y2) {
    if (x1 < 0 || y1 < 0 ||
    x1 >= game->size || y1 >= game->size)
        return false;
    if (x2 < 0 || y2 < 0 ||
    x2 >= game->size || y2 >= game->size)
        return false;

    Cell *sourceCell = gameGetCell(game, x1, y1), *sourceCellNumber = sourceCell;
    struct {
        int x,y;
    } Source;
    Source.x = x1;
    Source.y = y1;
    if (sourceCell->type != CELL_NUMBER) {
        if (sourceCell->line.source.x == -1 || sourceCell->line.source.y == -1 ) return false;
        Source.x = sourceCell->line.source.x;
        Source.y = sourceCell->line.source.y;
        sourceCellNumber = gameGetCell(game, sourceCell->line.source.x, sourceCell->line.source.y);
    }

    if (y1 == y2) {
        for (int x = min(x1, x2); x <= max(x1,x2); x++) {

            Cell *c = gameGetCell(game, x, y1);

            if (c->type != CELL_NUMBER) {

                if (c->type == CELL_LINE) {
                    if (c->line.source.x == Source.x && c->line.source.y == Source.y)
                        continue;
                    Cell *sourceLine = gameGetCell(game, c->line.source.x, c->line.source.y);
                    sourceLine->number.current -= 1;
                }

                if (sourceCell->type == CELL_NUMBER) {
                    c->line.source.x = x1;
                    c->line.source.y = y1;
                    c->type = CELL_LINE;
                    sourceCell->number.current += 1;
                    continue;
                }

                if (sourceCell->line.source.y == y1) {
                    c->line.source.x = sourceCell->line.source.x;
                    c->line.source.y = sourceCell->line.source.y;
                    c->type = CELL_LINE;
                    sourceCellNumber->number.current += 1;
                }

            }
            else if (x != x1)
                return true;

        }
    }

    if (x1 == x2) {
        for (int y = min(y1,y2); y <= max(y1,y2); y++) {

            Cell *c = gameGetCell(game, x1, y);

            if (c->type != CELL_NUMBER) {

                if (c->type == CELL_LINE) {
                    if (c->line.source.x == Source.x && c->line.source.y == Source.y)
                        continue;
                    Cell *sourceLine = gameGetCell(game, c->line.source.x, c->line.source.y);
                    sourceLine->number.current -= 1;
                }

                if (sourceCell->type == CELL_NUMBER) {
                    c->line.source.x = x1;
                    c->line.source.y = y1;
                    c->type = CELL_LINE;
                    sourceCell->number.current += 1;
                    continue;
                }

                if (sourceCell->line.source.x == x1) {
                    c->line.source.x = sourceCell->line.source.x;
                    c->line.source.y = sourceCell->line.source.y;
                    c->type = CELL_LINE;
                    sourceCellNumber->number.current += 1;
                }

            }
            else if (y != y1)
                return true;

        }
    }

    return true;
}

bool gameDeleteLine(Game *game, int x1, int y1, int x2, int y2) {
    if (x1 < 0 || y1 < 0 ||
    x1 >= game->size || y1 >= game->size)
        return false;
    if (x2 < 0 || y2 < 0 ||
    x2 >= game->size || y2 >= game->size)
        return false;

    Cell *sourceCell = gameGetCell(game, x1, y1);
    struct {
        int x,y;
    } Source;
    Source.x = x1;
    Source.y = y1;
    if (sourceCell->type != CELL_NUMBER) {
        if (sourceCell->line.source.x == -1 || sourceCell->line.source.y == -1 ) return false;
        Source.x = sourceCell->line.source.x;
        Source.y = sourceCell->line.source.y;
        sourceCell = gameGetCell(game, sourceCell->line.source.x, sourceCell->line.source.y);
    }

    if (y1 == y2) {
        for (int x = min(x1, x2); x <= max(x1, x2); x++) {

            Cell *c = gameGetCell(game, x, y1);

            if (c->type == CELL_VOID) continue;

            if (c->type != CELL_NUMBER) {

                if (c->line.source.x != Source.x || c->line.source.y != Source.y) {
                    Cell *sourceLine = gameGetCell(game, c->line.source.x, c->line.source.y);
                    sourceLine->number.current -= 1;
                } else {
                    sourceCell->number.current -= 1;
                }

                c->line.source.x = -1;
                c->line.source.y = -1;
                c->type = CELL_VOID;

            }
            else if (x != Source.x || y1 != Source.y)
                return true;
        }
    }

    if (x1 == x2 && y1 == y2) return true;

    if (x1 == x2) {
        for (int y = min(y1, y2); y <= max(y1, y2); y++) {

            Cell *c = gameGetCell(game, x1, y);

            if (c->type == CELL_VOID) continue;

            if (c->type != CELL_NUMBER) {

                if (c->line.source.x != Source.x || c->line.source.y != Source.y) {
                    Cell *sourceLine = gameGetCell(game, c->line.source.x, c->line.source.y);
                    sourceLine->number.current -= 1;
                } else {
                    sourceCell->number.current -= 1;
                }

                c->line.source.x = -1;
                c->line.source.y = -1;
                c->type = CELL_VOID;

            }
            else if (x1 != Source.x || y != Source.y)
                return true;
        }
    }
    return true;
}

bool gameFunctionLine(Game *game, int x1, int y1, int x2, int y2, bool (*function)(Game*, int, int, int, int)) {
    return function(game, x1, y1, x2, y2);
}