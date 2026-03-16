#pragma once

#include <stdlib.h>

#define EMPTY 0
#define PLAYER 1
#define TARGET 2
#define WALL 3
#define OPEN 4
#define CLOSED 5
#define PATH 6

typedef struct vector2
{
  int x;
  int y;
} Position;

typedef struct cell
{
  int col;
  int row;
  int G; // Distance from player
  int H; // Distance from target
  int F; // G + H
  int data; // 0 = empty, 1 = wall, 2 = player, 3 = target, 4 = open, 5 = closed, 6 = path
  struct cell *parent;
} Cell;

typedef struct cellList
{
  Cell **cell;
  int size;
  int capacity;
} CellList;

CellList* CreateCellList(int capacity, Cell *startingCell)
{
  if (capacity <= 0) capacity = 10;
  
  CellList *list = (CellList *)malloc(sizeof(CellList));
  list->size = 0;
  list->capacity = capacity;
  list->cell = (Cell **)malloc(sizeof(Cell *) * list->capacity);
  if (startingCell != NULL) {
    list->cell[list->size++] = startingCell;
  }
  return list;
}

void sortList(CellList *list)
{
  for (int i = 0; i < list->size - 1; ++i)
  {
    for (int j = 0; j < list->size - i - 1; ++j)
    {
      if (list->cell[j]->F > list->cell[j + 1]->F)
      {
        Cell* temp = list->cell[j];
        list->cell[j] = list->cell[j + 1];
        list->cell[j + 1] = temp;
      }
    }
  }
}

CellList* AddCellToList(CellList *list, Cell *cell)
{
  if (list->size >= list->capacity)
  {
    list->capacity *= 2;
    list->cell = (Cell **)realloc(list->cell, sizeof(Cell *) * list->capacity);
  }
  list->cell[list->size++] = cell;
 
  return list;
}

void RemoveCellFromList(CellList *list, Cell *cell)
{
  for (int i = 0; i < list->size; ++i)
  {
    if (list->cell[i]->col == cell->col && list->cell[i]->row == cell->row)
    {
      printf("Removing cell: (%d, %d)\n", cell->col, cell->row);
      for (int j = i; j < list->size - 1; ++j)
      {
        list->cell[j] = list->cell[j + 1];
      }
      --list->size;
      break;
    }
  }
}

int IsCellInList(CellList *list, Cell *cell)
{
  for (int i = 0; i < list->size; ++i)
  {
    if (list->cell[i]->col == cell->col && list->cell[i]->row == cell->row)
    {
      return 1;
    }
  }
  return 0;
}

void turnCellData(Cell *cell, int newData)
{
  if (cell == NULL) return;
  if (cell->data == TARGET || cell->data == PLAYER) return;
  
  cell->data = newData;
}

void FreeCellList(CellList *list)
{
  free(list->cell);
  free(list);
}