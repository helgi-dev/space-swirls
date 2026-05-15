#ifndef COLLISION_LOGIC
#define COLLISION_LOGIC

#include "main.h"

bool check_circle_collision(vector2D pos1, float rad1,
     vector2D pos2, float rad2);
void check_all_collisions(game_context *gctx);

#endif