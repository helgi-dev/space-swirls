/**
 * @file red_projectiles.h
 * @brief Sprite data and frame definitions for the red player's projectiles.
 */

#ifndef RED_PROJECTILES_H
#define RED_PROJECTILES_H

#include <stdint.h>

/** @brief Array containing RGB565 pixel data for the red projectiles. */
extern const uint16_t red_projectiles_array[];
/** @brief Total length of the sprite data array. */
extern const unsigned int red_projectiles_len;
/** @brief Total number of animation frames available for the red projectiles. */
extern const unsigned int red_projectiles_frame_count;

#endif // RED_PROJECTILES_H