#include "controller.h"
#include "game.h"
#include "renderer.h"

int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    SetTraceLogLevel(LOG_ERROR);
    int windowWidth = 630;
    int windowHeight = 630;
    InitWindow(windowWidth, windowHeight, "Four Winds");

    SetTargetFPS(60);

    Game game;
    if (gameInit(&game, 9)) return 1;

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
            GameFunction function =
                IsMouseButtonPressed(MOUSE_BUTTON_LEFT)
                    ? gameConnectLine
                    : gameDeleteLine;

            if (IsKeyDown(KEY_LEFT_CONTROL))
                function = gameSetCellNumber;

            if (IsKeyDown(KEY_LEFT_ALT))
                function = gameSetCellVoid;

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