/**
 * @file power_ups.h
 * @brief Sprite data and frame definitions for the collectible power-ups.
 */

#ifndef POWER_UPS_H
#define POWER_UPS_H

#include <stdint.h>

/** @brief Array containing RGB565 pixel data for all power-up sprites. */
extern const uint16_t power_ups_array[];
/** @brief Total length of the sprite data array. */
extern const unsigned int power_ups_len;
/** @brief Total number of animation frames available for the power-ups. */
extern const unsigned int power_ups_frame_count;

#endif // POWER_UPS_H