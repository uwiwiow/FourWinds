#include <raylib.h>

#include "controller.h"
#include "game.h"
#include "renderer.h"

int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    SetTraceLogLevel(LOG_ERROR);
    int windowWidth = 600;
    int windowHeight = 600;
    InitWindow(windowWidth, windowHeight, "Four Winds");

    SetTargetFPS(60);

    Game game;
    if (gameInit(&game, "lvl/8/1")) return 1;

    Controller controller;
    controllerInit(&controller);

    int length;
    Vector2 position = {.x = 0, .y = 0};
    if (windowHeight > windowWidth) {
        length = windowWidth;
        position.y = (float)(windowHeight - length) / 2;
    } else {
        length = windowHeight;
        position.x = (float)(windowWidth - length) / 2;
    }

    TableLayout layout = {.position = position, .cellLength =  (float)length / (float)game.size};
    Renderer renderer;
    rendererInit(&renderer, &game, layout);

    while (!WindowShouldClose()) {

        Vector2 mouse = GetMousePosition();
        int x = (int)((mouse.x - layout.position.x) / layout.cellLength);
        int y = (int)((mouse.y - layout.position.y) / layout.cellLength);
        ControllerChanges changes = {0};

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
            void (*function)(Game*, int, int, int, int) =
                IsMouseButtonPressed(MOUSE_BUTTON_LEFT)
                    ? (void (*)(Game*, int, int, int, int)) gameConnectLine
                    : (void (*)(Game*, int, int, int, int)) gameDeleteLine;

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