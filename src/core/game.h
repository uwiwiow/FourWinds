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

enum {
    N = 1,
    E = 2,
    S = 4,
    W = 8
};

typedef struct {
    CellType type;

    union {
        struct {
            int total;
        } number;

        struct {
            int rope;
        } line;
    };
} Cell;

typedef struct {
    int size;
    Cell *cells;
} Game;

int gameInit(Game *game, int size);
int gameInitLoad(Game *game, char *filename);
void gameDestroy(Game *game);

Cell *gameGetCell(Game *game, int x, int y);
Cell *gameGetCellIndex(Game *game, int index);
int gameCountNumberLines(Game *game, int x, int y);


typedef void (*GameFunction)(Game*, int, int, int, int);

void gameConnectLine(Game *game, int x1, int y1, int x2, int y2);
void gameDeleteLine(Game *game, int x1, int y1, int x2, int y2);
void gameSetCellNumber(Game *game, int x1, int y1, int x2, int y2);
void gameSetCellVoid(Game *game, int x1, int y1, int x2, int y2);

void gameFunction(Game *game, int x1, int y1, int x2, int y2, GameFunction function);

static inline int min(int a, int b) {
    return (a < b) ? a : b;
}

static inline int max(int a, int b) {
    return (a > b) ? a : b;
}


#endif //FOURWINDS_GAME_H
