/**
 * @file blue_player.h
 * @brief Sprite data and frame definitions for the blue player's spaceship.
 */

#ifndef BLUE_PLAYER_H
#define BLUE_PLAYER_H

#include <stdint.h>

/** @brief Array containing RGB565 pixel data for all frames of the blue player. */
extern const uint16_t blue_player_array[];
/** @brief Total length of the sprite data array. */
extern const unsigned int blue_player_len;
/** @brief Total number of animation frames available for the blue player. */
extern const unsigned int blue_player_frame_count;

#endif // BLUE_PLAYER_H