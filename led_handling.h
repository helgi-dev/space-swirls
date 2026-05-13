#ifndef LED_HANDLING_H
#define LED_HANDLING_H

#include "main.h"

// Colors for RGB LEDs (24-bit hex)
#define RGB_COLOR_NONE           0x000000
#define RGB_COLOR_QUICK_SHOOT    0xFFFF00 // Yellow
#define RGB_COLOR_SPEED_UP       0x00FFFF // Cyan
#define RGB_COLOR_SCATTER        0xFF8800 // Orange
#define RGB_COLOR_EXTRA_LIFE     0x00FF00 // Green
#define RGB_COLOR_SHIELD         0xFF00FF // Magenta

void update_leds(game_context *gctx);

#endif