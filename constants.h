#pragma once
#include "raylib.h"

#define SCREEN_WIDTH 256 * 4
#define SCREEN_HEIGHT 240 * 4
#define CELL_SIZE 32
#define COLUMNS SCREEN_WIDTH / CELL_SIZE
#define ROWS SCREEN_HEIGHT / CELL_SIZE

#define darkGrey (Color){26, 31, 40, 255}
#define green (Color){47, 230, 23, 255}
#define yellow (Color){237, 234, 4, 255}
#define red (Color){232, 18, 18, 255}
#define orange (Color){226, 116, 17, 255}
#define purple (Color){166, 0, 247, 255}
#define cyan (Color){21, 204, 209, 255}
#define blue (Color){13, 64, 216, 255}

static const Color colors[] = {darkGrey, green, yellow, red, orange, purple, cyan, blue};
