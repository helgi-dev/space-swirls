/**
 * @file blue_projectiles.h
 * @brief Sprite data and frame definitions for the blue player's projectiles.
 */

#ifndef BLUE_PROJECTILES_H
#define BLUE_PROJECTILES_H

#include <stdint.h>

/** @brief Array containing RGB565 pixel data for the blue projectiles. */
extern const uint16_t blue_projectiles_array[];
/** @brief Total length of the sprite data array. */
extern const unsigned int blue_projectiles_len;
/** @brief Total number of animation frames available for the blue projectiles. */
extern const unsigned int blue_projectiles_frame_count;

#endif // BLUE_PROJECTILES_H