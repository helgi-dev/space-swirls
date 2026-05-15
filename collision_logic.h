/**
 * @file collision_logic.h
 * @brief Logic for detecting collisions between game entities.
 */

#ifndef COLLISION_LOGIC
#define COLLISION_LOGIC

#include "main.h"

/**
 * @brief Checks if two circular areas overlap.
 * @param pos1 Center position of the first circle.
 * @param rad1 Radius of the first circle.
 * @param pos2 Center position of the second circle.
 * @param rad2 Radius of the second circle.
 * @return true if the circles overlap, false otherwise.
 */
bool check_circle_collision(vector2D pos1, float rad1,
     vector2D pos2, float rad2);

/**
 * @brief Checks and resolves all game collisions (projectiles, power-ups, players).
 * @param gctx Pointer to the global game context.
 */
void check_all_collisions(game_context *gctx);

#endif