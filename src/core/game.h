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

int gameInit(Game *game, char *filename);
void gameDestroy(Game *game);

Cell *gameGetCell(Game *game, int x, int y);
void gameSetCell(Game *game, Cell cell, int x, int y);
bool gameConnectLine(Game *game, int x1, int y1, int x2, int y2);
bool gameDeleteLine(Game *game, int x1, int y1, int x2, int y2);
bool gameFunctionLine(Game *game, int x1, int y1, int x2, int y2, bool (*function)(Game*, int, int, int, int));

static inline int min(int a, int b) {
    return (a < b) ? a : b;
}

static inline int max(int a, int b) {
    return (a > b) ? a : b;
}


#endif //FOURWINDS_GAME_H
