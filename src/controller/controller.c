//
// Created by uwiwiow on 12/17/26.
//

#include "controller.h"

#include <raylib.h>

void controllerInit(Controller *controller) {
    *controller = (Controller){0};
}

ControllerChanges controllerBeginConnection(Controller *controller, Game *game, int x, int y) {
    ControllerChanges changes = {0};

    Cell *cell = gameGetCell(game, x, y);

    if (cell == nullptr)
        return changes;

    controller->connecting = true;
    controller->start.x = x;
    controller->start.y = y;
    controller->current.x = x;
    controller->current.y = y;

    return changes;
}

ControllerChanges controllerUpdateConnection(Controller *controller, Game *game, int x, int y) {
    ControllerChanges changes = {0};

    if (!controller->connecting)
        return changes;

    Cell *cell = gameGetCell(game, x, y);

    if (cell == nullptr)
        return changes;

    controller->current.x = x;
    controller->current.y = y;

    changes.linesChanged = true;

    return changes;
}

ControllerChanges controllerEndConnection(Controller *controller, Game *game) {
    ControllerChanges changes = {0};

    if (!controller->connecting)
        return changes;

    gameFunctionLine(
        game,
        controller->start.x,
        controller->start.y,
        controller->current.x,
        controller->current.y,
        controller->connectionFunction
    );
    changes.linesChanged = true;
    changes.numbersChanged = true;

    controllerCancelConnection(controller);

    return changes;
}

void controllerCancelConnection(Controller *controller) {
    controller->connecting = false;
}
