#pragma once

#include <stdlib.h>

#define EMPTY 0
#define PLAYER 1
#define TARGET 2
#define WALL 3
#define OPEN 4
#define CLOSED 5
#define PATH 6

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

/* Interface (implementations are in cell.c) */
CellList* CreateCellList(int capacity, Cell *startingCell);
void sortList(CellList *list);
CellList* AddCellToList(CellList *list, Cell *cell);
void RemoveCellFromList(CellList *list, Cell *cell);
int IsCellInList(CellList *list, Cell *cell);
void turnCellData(Cell *cell, int newData);
int getCellDistance(Cell *a, Cell *b);
void FreeCellList(CellList *list);