#pragma once
#include "cell.h"

typedef struct player
{
  float x;
  float y;
  int status;
  float speed;
  CellList* path; // This can be expanded to hold the player's path
  float acc;
} Player;

void initPlayer(Player *player, int x, int y);
void setPlayerPath(Player *player, CellList *path);
void updatePlayer(Player *player, float deltaTime);
void drawPlayer(Player *player);