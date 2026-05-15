/**
 * @file red_player.h
 * @brief Sprite data and frame definitions for the red player's spaceship.
 */

#ifndef RED_PLAYER_H
#define RED_PLAYER_H

#include <stdint.h>

/** @brief Array containing RGB565 pixel data for all frames of the red player. */
extern const uint16_t red_player_array[];
/** @brief Total length of the sprite data array. */
extern const unsigned int red_player_len;
/** @brief Total number of animation frames available for the red player. */
extern const unsigned int red_player_frame_count;

#endif // RED_PLAYER_H