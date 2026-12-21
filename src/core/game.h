//
// Created by uwiwiow on 12/17/26.
//

#ifndef FOURWINDS_GAME_H
#define FOURWINDS_GAME_H

typedef enum {
    CELL_VOID,
    CELL_NUMBER,
    CELL_LINE
} CellType;

typedef struct {
    CellType type;

    union {
        struct {
            int total;
            int current;
        } number;

        struct {
            struct {
                int x, y;
            } source;
        } line;
    };
} Cell;

typedef struct {
    int size;
    Cell *cells;
} Game;

bool gameInit(Game *game, int size);
void gameDestroy(Game *game);

Cell *gameGetCell(Game *game, int x, int y);
bool gameConnectLine(Game *game, int x1, int y1, int x2, int y2);
bool gameDeleteLine(Game *game, int x1, int y1, int x2, int y2);
bool gameFunctionLine(Game *game, int x1, int y1, int x2, int y2, bool (*function)(Game*, int, int, int, int));

#endif //FOURWINDS_GAME_H
