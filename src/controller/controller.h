//
// Created by uwiwiow on 12/17/26.
//

#ifndef FOURWINDS_CONTROLLER_H
#define FOURWINDS_CONTROLLER_H

#include "game.h"

typedef struct {
    bool connecting;
    void (*connectionFunction)(Game*, int, int, int, int);

    struct {
        int x,y;
    } start;

    struct {
        int x,y;
    } current;

} Controller;

typedef struct {
    bool numbersChanged;
    bool linesChanged;
} ControllerChanges;

void controllerInit(Controller *controller);

ControllerChanges controllerBeginConnection(Controller *controller, Game *game, int x, int y);
ControllerChanges controllerUpdateConnection(Controller *controller, Game *game, int x, int y);
ControllerChanges controllerEndConnection(Controller *controller, Game *game);

void controllerCancelConnection(Controller *controller);

#endif //FOURWINDS_CONTROLLER_H
