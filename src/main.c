#include <raylib.h>
#include <stdint.h>

#define _i (int)
#define _f (float)

enum type {Void, Number, Line};
enum state {None, Incomplete, Complete, Wrong, Right, Vertical, Horizontal};
typedef struct cell {
    enum type type; // Void, Number, Line
    enum state state; // None, Vertical, Horizontal, Incomplete, Complete, Wrong, Right
    uint8_t value; // Number -> number to display , Line -> cells from source
} cell;


int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(900, 600, "Four Winds");

    SetTargetFPS(60);

    constexpr int tableSize = 8;
    constexpr float tableLength = 560.0f;
    constexpr float cellLength = tableLength / _f tableSize;
    const Vector2 canvasPos = {.x = 0.0f, .y = 0.0f};
    cell table[tableSize][tableSize] = {0};

    const Color colors[5] = {{.r = 233, .g = 241, .b = 245, .a = 0xff}, // None
                            {.r = 199, .g = 210, .b = 242, .a = 0xff},  // Incomplete
                            {.r = 103, .g = 126, .b = 194, .a = 0xff},  // Complete
                            {.r = 194, .g = 103, .b = 103, .a = 0xff},  // Wrong
                            {.r = 103, .g = 194, .b = 121, .a = 0xff}}; // Right

    // todo remove
    table[0][1] = (cell){.type = Number, .state = Incomplete, .value = 1};
    table[0][2] = (cell){.type = Number, .state = Complete, .value = 2};
    table[0][3] = (cell){.type = Number, .state = Wrong, .value = 3};
    table[0][4] = (cell){.type = Number, .state = Right, .value = 4};
    //

    Image image = GenImageColor(_i tableLength, _i tableLength, colors[None]);

    for (int y = 0; y < tableSize; y++) {
        for (int x = 0; x < tableSize; x++) {
            ImageDrawRectangle(&image, _i canvasPos.x + x* _i cellLength, _i canvasPos.y + y* _i cellLength, _i cellLength, _i cellLength, colors[table[x][y].state]);
        }
    }

    Texture texture = {};

    while (!WindowShouldClose()) {
        texture = LoadTextureFromImage(image);

        BeginDrawing();
        ClearBackground(BLACK);

        DrawTextureV(texture, canvasPos, WHITE);

        EndDrawing();
    }

    UnloadImage(image);
    UnloadTexture(texture);

    CloseWindow();

    return 0;
}
