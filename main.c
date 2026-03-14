#include<stdio.h>
#include<stdlib.h>
#include <raylib.h>

#define SCREEN_WIDTH 256 * 4
#define SCREEN_HEIGHT 240 * 4
#define CELL_SIZE 32
#define COLUMNS SCREEN_WIDTH / CELL_SIZE
#define ROWS SCREEN_HEIGHT / CELL_SIZE

#define EMPTY 0
#define PLAYER 1
#define TARGET 2
#define SEARCHED = 4;

const Color darkGrey = {26, 31, 40, 255};
const Color green = {47, 230, 23, 255};
const Color yellow = {237, 234, 4, 255};
const Color red = {232, 18, 18, 255};
const Color orange = {226, 116, 17, 255};
const Color purple = {166, 0, 247, 255};
const Color cyan = {21, 204, 209, 255};
const Color blue = {13, 64, 216, 255};

Color colors[] = {darkGrey, green, yellow, red, orange, purple, cyan, blue};

typedef struct cell
{
  int col;
  int row;
  int G; // Distance from player
  int H; // Distance from target
  int F; // G + H
  int data; // 0 = empty, 1 = wall, 2 = player, 3 = target, 4 = searched
} Cell;

Cell *searchList[ROWS * COLUMNS];

typedef struct vector2
{
  int x;
  int y;
} Position;

Position playerPos = {4, 4};
Position lastTargetPos = {0, 0};
Cell grid[ROWS][COLUMNS];
Position wallData[] = {

};


void initGrid()
{
  for (int i = 0; i < ROWS; ++i) 
  {
    for (int j = 0; j < COLUMNS; ++j) 
    {
      Cell *cell = &grid[i][j];
      cell->G = 0;
      cell->H = 0;
      cell->F = 0;
      cell->data = 0;
    }
  }
  for (int i = 0; i < (int)(sizeof(wallData) / sizeof(Position)); ++i) 
  {
    Position data = wallData[i];
    grid[data.y][data.x].data = 3;
  }
  grid[playerPos.y][playerPos.x].data = PLAYER;
}

void drawGrid()
{
  for (int i = 0; i < ROWS; ++i) 
  {
    for (int j = 0; j < COLUMNS; ++j) 
    {
      Cell *cell = &grid[i][j];
      DrawRectangle(
        j * CELL_SIZE + 1,
        i * CELL_SIZE + 1,
        CELL_SIZE-1,
        CELL_SIZE-1,
        colors[cell->data]
      );
      if (cell->data == 0 &&
        !(lastTargetPos.x == j && lastTargetPos.y == i) &&
        !(playerPos.x == j && playerPos.y == i)
      )
      {
        DrawText(TextFormat("%d", cell->F), j * CELL_SIZE + 10, i * CELL_SIZE + 10, 15, BLACK);
      }
    }
  }
}

void updateCellPathValues()
{
  for (int i = 0; i < ROWS; ++i)
  {
    for (int j = 0; j < COLUMNS; ++j)
    {
      Cell *cell = &grid[i][j];
      cell->G = abs(playerPos.x - j) + abs(playerPos.y - i);
      cell->H = abs(lastTargetPos.x - j) + abs(lastTargetPos.y - i);
      cell->F = cell->G + cell->H;
    }
  }
}

void search()
{
  if (true) 
  {
    
  }
}

int main()
{
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Pathfinder");
  SetTargetFPS(60);

  initGrid();
  while(!WindowShouldClose())
  {
    // Update

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) 
    {
      Vector2 mousePos = GetMousePosition();
      int col = mousePos.x / CELL_SIZE;
      int row = mousePos.y / CELL_SIZE;
      if (col >= 0 && col < COLUMNS && row >= 0 && row < ROWS) 
      {
        grid[(int)lastTargetPos.y][(int)lastTargetPos.x].data = EMPTY; // Clear previous target
        Cell *cell = &grid[row][col];
        cell->data = TARGET;
        lastTargetPos = (Position){col, row};
        updateCellPathValues();
      }
    }
    // Draw
    BeginDrawing();
    ClearBackground(BLACK);
    drawGrid();
    EndDrawing();
  }

  return 0;
}