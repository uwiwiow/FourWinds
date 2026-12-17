#include <raylib.h>
#include <stdint.h>

#define _i (int)
#define _f (float)

typedef struct cell {
    // type of cell
    enum {Void, Number, Line}
        type;

    // state of cell, 0 apply to any, 1 - 4 type Number, 5 - 6 type Line
    enum {None, Incomplete, Complete, Wrong, Right, Vertical, Horizontal}
        state;

    // type number: total, total number shown in screen; current, current amount of lines connected. type line: source, the source of the line, x and y value.
    union {
        struct {
            int total;
            int current;
        } number;

        struct {
            int x, y;
        } source;
    };

} cell;

typedef struct {
    const int size ;
    const float length;
    const Vector2 position;
    const float cellLength;
} Table;

static const Color colors[5] = {{.r = 233, .g = 241, .b = 245, .a = 0xff}, // None
                        {.r = 199, .g = 210, .b = 242, .a = 0xff},  // Incomplete
                        {.r = 103, .g = 126, .b = 194, .a = 0xff},  // Complete
                        {.r = 194, .g = 103, .b = 103, .a = 0xff},  // Wrong
                        {.r = 103, .g = 194, .b = 121, .a = 0xff}}; // Right

void generateGridImage(Table table, cell grid[table.size][table.size], Image *image);

int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(560, 560, "Four Winds");

    SetTargetFPS(60);

    const Table table = {.size = 8, .length = 560.0f, .position = {.x = 0.0f, .y = 0.0f}, .cellLength = 560.0f / 8.0f};
    cell grid[table.size][table.size] = {};

    Image gridImage = GenImageColor(_i table.length, _i table.length, colors[None]);

    for (int x = 1; x < table.size; x++) { ImageDrawLineV(&gridImage, (Vector2){.x = _f x * table.cellLength + table.position.x, .y = table.position.y}, (Vector2){.x = _f x * table.cellLength + table.position.x, .y = table.position.y + table.length}, LIGHTGRAY); }
    for (int y = 1; y < table.size; y++) { ImageDrawLineV(&gridImage, (Vector2){.x = table.position.x, .y = _f y * table.cellLength + table.position.y}, (Vector2){.x = table.position.x + table.length, .y = _f y * table.cellLength + table.position.y}, LIGHTGRAY); }

    Texture gridTexture = LoadTextureFromImage(gridImage);


    Image numberImage = GenImageColor(_i table.length, _i table.length, BLANK);
    Texture numberTexture = LoadTextureFromImage(numberImage);

    Image lineImage = GenImageColor(_i table.length, _i table.length, BLANK);
    Texture lineTexture = LoadTextureFromImage(lineImage);


    // todo remove
    grid[1][0] = (cell){.type = Number, .state = Incomplete, .number.total = 1};
    grid[2][0] = (cell){.type = Number, .state = Complete, .number.total = 2};
    grid[3][0] = (cell){.type = Number, .state = Wrong, .number.total = 3};
    grid[4][0] = (cell){.type = Number, .state = Right, .number.total = 4};
    //

    generateGridImage(table, grid, &numberImage);

    while (!WindowShouldClose()) {

        UpdateTexture(numberTexture, numberImage.data);

        BeginDrawing();
        ClearBackground(BLACK);

        DrawTextureV(gridTexture, table.position, WHITE);
        DrawTextureV(numberTexture, table.position, WHITE);
        DrawTextureV(lineTexture, table.position, WHITE);

        EndDrawing();
    }

    UnloadTexture(gridTexture);
    UnloadImage(gridImage);

    UnloadTexture(numberTexture);
    UnloadImage(numberImage);

    UnloadTexture(lineTexture);
    UnloadImage(lineImage);

    CloseWindow();

    return 0;
}

void generateGridImage(Table table, cell grid[table.size][table.size], Image *image) {
    for (int y = 0; y < table.size; y++) {
        for (int x = 0; x < table.size; x++) {
            switch (grid[x][y].type) {
                case Void:
                case Line:
                    continue;
                case Number:
                    ImageDrawRectangle(image, _i table.position.x + x* _i table.cellLength, _i table.position.y + y* _i table.cellLength, _i table.cellLength, _i table.cellLength, colors[grid[x][y].state]);
                    ImageDrawText(image, TextFormat("%d", grid[x][y].number.total), _i table.cellLength / 2 - MeasureText(TextFormat("%d", grid[x][y].number.total), _i table.cellLength / 2) / 2 + x * _i table.cellLength, _i table.cellLength / 4 + y * _i table.cellLength, _i table.cellLength / 2, BLACK);
                default:
            }
        }
    }
}

void drawLineImage(Table table, cell grid[table.size][table.size], Image *image) {}