#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>

#include "cell.h"
#include "constants.h"
#include "structures.h"
#include "grid.h"
#include "player.h"

Cell *searchList[ROWS * COLUMNS];
Position lastTargetPos = {0, 0};
Cell grid[ROWS][COLUMNS];
Position wallData[] = {
  {1, 1}, {3, 1}, {4, 1}, {5, 1}, {6, 1}, {8, 1}, {9, 1}, {10, 1},
  {12, 1}, {13, 1}, {14, 1}, {16, 1}, {17, 1}, {18, 1}, {20, 1}, {21, 1},
  {22, 1}, {24, 1}, {25, 1}, {26, 1}, {28, 1}, {29, 1}, {30, 1},

  {1, 3}, {2, 3}, {3, 3}, {5, 3}, {6, 3}, {7, 3}, {9, 3}, {10, 3},
  {11, 3}, {13, 3}, {14, 3}, {15, 3}, {17, 3}, {18, 3}, {19, 3}, {21, 3},
  {22, 3}, {23, 3}, {25, 3}, {26, 3}, {27, 3}, {29, 3}, {30, 3},

  {1, 5}, {3, 5}, {4, 5}, {5, 5}, {7, 5}, {8, 5}, {9, 5}, {11, 5},
  {12, 5}, {13, 5}, {15, 5}, {16, 5}, {17, 5}, {19, 5}, {20, 5}, {21, 5},
  {23, 5}, {24, 5}, {25, 5}, {27, 5}, {28, 5}, {29, 5},

  {1, 7}, {2, 7}, {3, 7}, {4, 7}, {6, 7}, {7, 7}, {8, 7}, {10, 7},
  {11, 7}, {12, 7}, {14, 7}, {15, 7}, {16, 7}, {18, 7}, {19, 7}, {20, 7},
  {22, 7}, {23, 7}, {24, 7}, {26, 7}, {27, 7}, {28, 7}, {30, 7},

  {1, 9}, {2, 9}, {4, 9}, {5, 9}, {6, 9}, {8, 9}, {9, 9}, {10, 9},
  {12, 9}, {13, 9}, {14, 9}, {16, 9}, {17, 9}, {18, 9}, {20, 9}, {21, 9},
  {22, 9}, {24, 9}, {25, 9}, {26, 9}, {28, 9}, {29, 9}, {30, 9},

  {6, 2}, {6, 4}, {6, 6}, {6, 8}, {6, 10}, {6, 12}, {6, 14}, {6, 16},
  {6, 18}, {6, 20}, {6, 22}, {6, 24}, {6, 26}, {6, 28},

  {14, 2}, {14, 4}, {14, 6}, {14, 8}, {14, 10}, {14, 12}, {14, 14}, {14, 16},
  {14, 18}, {14, 20}, {14, 22}, {14, 24}, {14, 26}, {14, 28},

  {22, 2}, {22, 4}, {22, 6}, {22, 8}, {22, 10}, {22, 12}, {22, 14}, {22, 16},
  {22, 18}, {22, 20}, {22, 22}, {22, 24}, {22, 26}, {22, 28},

  {30, 2}, {30, 4}, {30, 6}, {30, 8}, {30, 10}, {30, 12}, {30, 14}, {30, 16},
  {30, 18}, {30, 20}, {30, 22}, {30, 24}, {30, 26}, {30, 28}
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
      cell->solid = false;
    }
  }
  for (int i = 0; i < (int)(sizeof(wallData) / sizeof(Position)); ++i)
  {
    Position data = wallData[i];
    grid[data.row][data.col].solid = true;
  }
}

void resetSearchData()
{
  for (int i = 0; i < ROWS; ++i)
  {
    for (int j = 0; j < COLUMNS; ++j)
    {
      Cell *cell = &grid[i][j];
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
          colors[cell->solid]);
    }
  }
}

void updateCellPathValues(Player *player)
{
  for (int i = 0; i < ROWS; ++i)
  {
    for (int j = 0; j < COLUMNS; ++j)
    {
      Cell *cell = &grid[i][j];
      cell->G = abs((int)(player->x) - j) + abs((int)(player->y) - i);
      cell->H = abs(lastTargetPos.col - j) + abs(lastTargetPos.row - i);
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
  // Reverse the path
  for (int i = 0; i < path->size / 2; ++i)
  {
    Cell *temp = path->cell[i];
    path->cell[i] = path->cell[path->size - i - 1];
    path->cell[path->size - i - 1] = temp;
  }
  return path;
}

Position defineNewTargetPosition(int col, int row, Player *player)
{
  bool isValidPosition = false;
  Position newPos = {col, row};
  while(!isValidPosition)
  { 
    bool isPosSolid = grid[newPos.row][newPos.col].solid;
    Cell *leftNeighbor = (newPos.col > 0) ? &grid[newPos.row][newPos.col - 1] : NULL;
    Cell *topNeighbor = (newPos.row > 0) ? &grid[newPos.row - 1][newPos.col] : NULL;
    Cell *rightNeighbor = (newPos.col < COLUMNS - 1) ? &grid[newPos.row][newPos.col + 1] : NULL;
    Cell *bottomNeighbor = (newPos.row < ROWS - 1) ? &grid[newPos.row + 1][newPos.col] : NULL;
    Cell *neighbors[] = {leftNeighbor, topNeighbor, rightNeighbor, bottomNeighbor};
      
    for (int i = 0; i < 4; ++i)
    {
      if (neighbors[i] != NULL)
      {
        neighbors[i]->G = abs((int)(player->x) - neighbors[i]->col) + abs((int)(player->y) - neighbors[i]->row);

        if (!neighbors[i]->solid && !isPosSolid)
        {
          isValidPosition = true;
        }
      } 
    }

    if (!isValidPosition)
    {
      for (int i = 0; i < 4; ++i)
      {
        if (neighbors[i] == NULL) continue;
        for (int j = 0; j < 4; ++j)
        {
          if (neighbors[j] != NULL && neighbors[i]->G < neighbors[j]->G)
          {
            Cell *temp = neighbors[i];
            neighbors[i] = neighbors[j];
            neighbors[j] = temp;
          }
        }
      }

      newPos.col = neighbors[0]->col;
      newPos.row = neighbors[0]->row;
    }
  }

  return newPos;
}

CellList *search(Player *player)
{
  resetSearchData();
  Cell *startCell = &grid[(int)(player->y)][(int)(player->x)];

  startCell->G = 999; // COLUMNS * ROWS;
  startCell->H = abs(lastTargetPos.col - (int)(player->x)) + abs(lastTargetPos.row - (int)(player->y));
  startCell->F = startCell->G + startCell->H;

  CellList *openList = CreateCellList(10, startCell);
  CellList *closedList = CreateCellList(10, NULL);
  startCell->parent = NULL;
  AddCellToList(openList, startCell);
  updateCellPathValues(player);
  while (openList->size > 0)
  {
    sortList(openList);
    Cell *closestCell = openList->cell[0];
    if (closestCell->col == lastTargetPos.col && closestCell->row == lastTargetPos.row)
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
      if (neighbor == NULL || neighbor->solid || IsCellInList(closedList, neighbor))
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
      neighbor->H = abs(lastTargetPos.col - neighbor->col) + abs(lastTargetPos.row - neighbor->row);
      neighbor->F = neighbor->G + neighbor->H;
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
  CellList *path = NULL;
  Player player;
  initPlayer(&player, 4, 4);
  initGrid();
  float dt;
  while (!WindowShouldClose())
  {
    // Update
    dt = GetFrameTime();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
      Vector2 mousePos = GetMousePosition();
      int col = mousePos.x / CELL_SIZE;
      int row = mousePos.y / CELL_SIZE;

      if (col >= 0 && col < COLUMNS && row >= 0 && row < ROWS)
      {
        Position newTargetPos = defineNewTargetPosition(col, row, &player);
        lastTargetPos = newTargetPos;
        setPlayerPath(&player, search(&player));
      }
    }
    updatePlayer(&player, dt); // Update player immediately after setting path
    // Draw
    BeginDrawing();
    ClearBackground(BLACK);
    drawGrid();
    drawPlayer(&player);
    EndDrawing();
  }
  if (path != NULL) FreeCellList(path);
  path = NULL;
  return 0;
}