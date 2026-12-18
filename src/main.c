#include <raylib.h>
#include "game.h"
#include "renderer.h"

void drawGrid(Game *game, TableLayout layout, Image *image);

int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(560, 560, "Four Winds");

    SetTargetFPS(60);

    Game game;
    gameInit(&game, 8);

    TableLayout layout = {.position = {.x = 0.0f, .y = 0.0f}, .cellLength = 70.0f};

    Renderer renderer;

    rendererInit(&renderer, &game, layout);

    // todo remove
    *gameGetCell(&game, 1, 0) = (Cell){.type = CELL_NUMBER, .number.state = NUMBER_INCOMPLETE, .number.total = 1};
    *gameGetCell(&game, 2, 0) = (Cell){.type = CELL_NUMBER, .number.state = NUMBER_COMPLETE, .number.total = 2};
    *gameGetCell(&game, 3, 0) = (Cell){.type = CELL_NUMBER, .number.state = NUMBER_WRONG, .number.total = 3};
    *gameGetCell(&game, 4, 0) = (Cell){.type = CELL_NUMBER, .number.state = NUMBER_RIGHT, .number.total = 4};
    //

    while (!WindowShouldClose()) {

        BeginDrawing();
        ClearBackground(BLACK);

        rendererDraw(&renderer, &game, layout);

        EndDrawing();
    }

    rendererDestroy(&renderer);
    gameDestroy(&game);

    CloseWindow();

    return 0;
}