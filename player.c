#include <math.h>

#include "player.h"
#include "constants.h"

#define EPSILON 0.01f
#define PLAYER_SPEED 5.0f

void initPlayer(Player *player, int x, int y)
{
  player->x = (float)x;
  player->y = (float)y;
  player->status = 0; // Idle
  player->speed = PLAYER_SPEED; // Cells per second
  player->path = NULL;
}

void drawPlayer(Player *player)
{
  DrawCircle(player->x * CELL_SIZE + CELL_SIZE / 2, player->y * CELL_SIZE + CELL_SIZE / 2, CELL_SIZE / 3, RED);
}

void setPlayerPath(Player *player, CellList *path)
{
  player->path = path;
}

void updatePlayer(Player *player, float deltaTime)
{
  if (player->path == NULL) return;
  if (player->path->size == 0) return;

  Cell *nextCell = player->path->cell[0];
  float step = player->speed * deltaTime;
  float dx = nextCell->col - player->x;
  float dy = nextCell->row - player->y;
  float dist = sqrt(dx * dx + dy * dy);
  float move = fmin(step, dist);

  float px = (dist > 0) ? (dx / dist) * move : 0;
  float py = (dist > 0) ? (dy / dist) * move : 0;
  
  player->x += px;
  player->y += py;

  if (dist <= step + EPSILON)
  {
    player->x = nextCell->col;
    player->y = nextCell->row;
    // Remove the reached cell from the path
    for (int i = 0; i < player->path->size - 1; ++i)
    {
      player->path->cell[i] = player->path->cell[i + 1];
    }
    --player->path->size;
  }
}