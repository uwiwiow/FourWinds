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

typedef enum {
    NUMBER_INCOMPLETE = 1,
    NUMBER_COMPLETE,
    NUMBER_WRONG,
    NUMBER_RIGHT
} NumberState;

typedef enum {
    LINE_VERTICAL,
    LINE_HORIZONTAL
} LineOrientation;

typedef struct {
    CellType type;

    union {
        struct {
            int total;
            int current;
            NumberState state;
        } number;

        struct {
            int x, y;
            LineOrientation orientation;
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

#endif //FOURWINDS_GAME_H
