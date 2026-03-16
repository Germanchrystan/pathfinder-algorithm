#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include "cell.h"

#define SCREEN_WIDTH 256 * 4
#define SCREEN_HEIGHT 240 * 4
#define CELL_SIZE 32
#define COLUMNS SCREEN_WIDTH / CELL_SIZE
#define ROWS SCREEN_HEIGHT / CELL_SIZE

const Color darkGrey = {26, 31, 40, 255};
const Color green = {47, 230, 23, 255};
const Color yellow = {237, 234, 4, 255};
const Color red = {232, 18, 18, 255};
const Color orange = {226, 116, 17, 255};
const Color purple = {166, 0, 247, 255};
const Color cyan = {21, 204, 209, 255};
const Color blue = {13, 64, 216, 255};

Color colors[] = {darkGrey, green, yellow, red, orange, purple, cyan, blue};

Cell *searchList[ROWS * COLUMNS];

Position playerPos = {4, 4};
Position lastTargetPos = {0, 0};
Cell grid[ROWS][COLUMNS];
Position wallData[] = {
  {1, 1}, {2, 1}, {3, 1}, {4, 1}, {5, 1}, {6, 1}, {7, 1},
  {1, 2}, {7, 2},
  {7, 6},
  {1, 7}, {2, 7}, {3, 7}, {4, 7}, {5, 7}, {6, 7}
};

void initGrid()
{
  for (int i = 0; i < ROWS; ++i)
  {
    for (int j = 0; j < COLUMNS; ++j)
    {
      Cell *cell = &grid[i][j];
      cell->col = j;
      cell->row = i;
      cell->G = 0;
      cell->H = 0;
      cell->F = 0;
      cell->data = 0;
    }
  }
  for (int i = 0; i < (int)(sizeof(wallData) / sizeof(Position)); ++i)
  {
    Position data = wallData[i];
    grid[data.y][data.x].data = WALL;
  }
  grid[playerPos.y][playerPos.x].data = PLAYER;
}

void resetSearchData()
{
  for (int i = 0; i < ROWS; ++i)
  {
    for (int j = 0; j < COLUMNS; ++j)
    {
      Cell *cell = &grid[i][j];
      if (cell->data == OPEN || cell->data == CLOSED || cell->data == PATH)
      {
        cell->data = EMPTY;
      }
      cell->G = 0;
      cell->H = 0;
      cell->F = 0;
      cell->parent = NULL;
    }
  }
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
          CELL_SIZE - 1,
          CELL_SIZE - 1,
          colors[cell->data]);
      if (cell->data == 0 &&
          !(lastTargetPos.x == j && lastTargetPos.y == i) &&
          !(playerPos.x == j && playerPos.y == i))
      {
        DrawText(TextFormat("%d", cell->G), j * CELL_SIZE + 10, i * CELL_SIZE + 10, 15, BLACK);
      }
    }
  }
}

int getCellDistance(Cell *a, Cell *b)
{
  return abs(a->col - b->col) + abs(a->row - b->row);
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

CellList *reconstructPath(Cell *current)
{
  CellList *path = CreateCellList(10, NULL);
  while (current != NULL)
  {
    AddCellToList(path, current);
    current = current->parent;
  }
  return path;
}

CellList *search()
{
  resetSearchData();
  Cell *startCell = &grid[playerPos.y][playerPos.x];

  startCell->G = 999; // COLUMNS * ROWS;
  startCell->H = abs(lastTargetPos.x - playerPos.x) + abs(lastTargetPos.y - playerPos.y);
  startCell->F = startCell->G + startCell->H;

  CellList *openList = CreateCellList(10, startCell);
  CellList *closedList = CreateCellList(10, NULL);
  startCell->parent = NULL;
  AddCellToList(openList, startCell);
  updateCellPathValues();
  while (openList->size > 0)
  {
    sortList(openList);
    Cell *closestCell = openList->cell[0];
    if (closestCell->data == TARGET)
    {
      CellList *path = reconstructPath(closestCell);
      FreeCellList(openList);
      FreeCellList(closedList);
      return path;
    }

    RemoveCellFromList(openList, closestCell);
    AddCellToList(closedList, closestCell);

    Cell *neighbors[] = {
        (closestCell->col > 0) ? &grid[closestCell->row][closestCell->col - 1] : NULL,
        (closestCell->row > 0) ? &grid[closestCell->row - 1][closestCell->col] : NULL,
        (closestCell->col < COLUMNS - 1) ? &grid[closestCell->row][closestCell->col + 1] : NULL,
        (closestCell->row < ROWS - 1) ? &grid[closestCell->row + 1][closestCell->col] : NULL};
    
    for (int i = 0; i < 4; ++i)
    {
      Cell *neighbor = neighbors[i];
      if (neighbor == NULL || neighbor->data == WALL || IsCellInList(closedList, neighbor))
        continue;
        
      int tentativeG = closestCell->G + getCellDistance(closestCell, neighbor);
      
      if (!IsCellInList(openList, neighbor)) 
      {
        AddCellToList(openList, neighbor);
      }
      else if (tentativeG >= neighbor->G)
        continue;

      neighbor->parent = closestCell;
      neighbor->G = tentativeG;
      neighbor->H = abs(lastTargetPos.x - neighbor->col) + abs(lastTargetPos.y - neighbor->row);
      neighbor->F = neighbor->G + neighbor->H;
      turnCellData(neighbor, OPEN);
    }
  }

  FreeCellList(openList);
  FreeCellList(closedList);
  return NULL;
}

int main()
{
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Pathfinder");
  SetTargetFPS(60);
  initGrid();
  while (!WindowShouldClose())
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
        
        CellList *path = search();
        if (path != NULL)
        {
          for (int i = 0; i < path->size; ++i)
          {
            Cell *pathCell = path->cell[i];
            turnCellData(pathCell, PATH);
          }
          FreeCellList(path);
        }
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