/**
 * @file bounds_check.h
 * @brief Handling of screen boundaries and angle normalization.
 */

#ifndef BOUNDS_CHECK
#define BOUNDS_CHECK

#include "main.h"

/**
 * @brief Keeps the player within the screen boundaries.
 * @param p Pointer to the player structure.
 */
void check_bounds_player(player *p);

/**
 * @brief Checks if a projectile has flown out of bounds.
 * @param p Pointer to the projectile structure.
 * @return EXIT_FAILURE if out of bounds, EXIT_SUCCESS otherwise.
 */
int check_bounds_projectile(projectile *p);

/**
 * @brief Normalizes the player's angle to be strictly within 0-359 degrees.
 * @param p Pointer to the player structure.
 */
void check_angle(player *p);

#endif