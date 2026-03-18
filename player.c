#include "player.h"
#include "constants.h"
void initPlayer(Player *player, int x, int y)
{
  player->x = x;
  player->y = y;
  player->status = 0; // Idle
  player->speed = 25.0f; // Cells per second
  player->path = NULL;
  player->acc = 0.0f;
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

  player->acc += player->speed * deltaTime;
  if (player->acc < 1.0f) return; // Wait until we have enough "accumulated speed" to move to the next cell
  player->acc = 0.0f; // Reset accumulated speed after moving
  Cell *nextCell = player->path->cell[0];
  if (player->x < nextCell->col) player->x++;
  else if (player->x > nextCell->col) player->x--;

  if (player->y < nextCell->row) player->y++;
  else if (player->y > nextCell->row) player->y--;

  if (
    player->x == nextCell->col &&
    player->y == nextCell->row
  )
  {
    // Remove the reached cell from the path
    for (int i = 0; i < player->path->size - 1; ++i)
    {
      player->path->cell[i] = player->path->cell[i + 1];
    }
    --player->path->size;
  }
}