# Four Winds

A C implementation of the Four Winds puzzle, built with raylib. The game core can initialize an empty board with `gameInit(&game, size)` or load a level from a file with `gameInitLoad(&game, filename)`.

Level files use comma-separated values: the first line contains the board size; each following line contains a cell index and its required line count. Cell indices are zero-based and increase from left to right, then top to bottom.

## Requirements

- CMake
- A C-compatible compiler
- Raylib

## Build

```sh
cmake -S . -B build
cmake --build build
```

The executable is generated at `build/fourwinds`.

## Controls

- Drag with the left mouse button to draw a line.
- Drag with the right mouse button to erase a line.
- Hold `Ctrl` to turn the cell into a numbered cell whose value is its connected line count.
- Hold `Alt` to make the cell type empty.
- Press `Esc` to close the window.
