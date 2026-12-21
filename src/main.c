#include <raylib.h>

#include "controller.h"
#include "game.h"
#include "renderer.h"

int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(560, 560, "Four Winds");

    SetTargetFPS(60);

    Game game;
    gameInit(&game, 8);

    Controller controller;
    controllerInit(&controller);

    TableLayout layout = {.position = {.x = 0.0f, .y = 0.0f}, .cellLength = 70.0f};
    Renderer renderer;
    rendererInit(&renderer, &game, layout);

    // todo remove
    *gameGetCell(&game, 1, 0) = (Cell){.type = CELL_NUMBER, .number = {.total = 6, .current = 0}};
    //

    while (!WindowShouldClose()) {

        Vector2 mouse = GetMousePosition();
        int x = (int)((mouse.x - layout.position.x) / layout.cellLength);
        int y = (int)((mouse.y - layout.position.y) / layout.cellLength);
        ControllerChanges changes = {0};

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
            bool (*function)(Game*, int, int, int, int) =
                IsMouseButtonPressed(MOUSE_BUTTON_LEFT)
                    ? (bool (*)(Game*, int, int, int, int)) gameConnectLine
                    : (bool (*)(Game*, int, int, int, int)) gameDeleteLine;

            changes = controllerBeginConnection(&controller, &game, x, y);
            controller.connectionFunction = function;
        }

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
            controllerCancelConnection(&controller);

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) || IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
            changes = controllerUpdateConnection(&controller, &game, x, y);

        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) || IsMouseButtonReleased(MOUSE_BUTTON_RIGHT))
            changes = controllerEndConnection(&controller, &game);

        renderer.numbersDirty |= changes.numbersChanged;
        renderer.linesDirty |= changes.linesChanged;

        BeginDrawing();
        ClearBackground(colors[COLOR_NONE]);

        rendererDraw(&renderer, &game, layout);

        EndDrawing();
    }

    rendererDestroy(&renderer);
    gameDestroy(&game);

    CloseWindow();

    return 0;
}