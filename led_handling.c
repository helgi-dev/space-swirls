#include "led_handling.h"
#include "main_visuals.h" // Needed to access mem_base
#include "mzapo_regs.h"

uint32_t get_powerup_color(power_up_type type) {
    switch (type) {
        case QUICKER_SHOOTING: return RGB_COLOR_QUICK_SHOOT;
        case FASTER_MOVEMENT:  return RGB_COLOR_SPEED_UP;
        case SCATTER_SHOT:     return RGB_COLOR_SCATTER;
        case ADD_LIVES:        return RGB_COLOR_EXTRA_LIFE;
        case SHIELD:           return RGB_COLOR_SHIELD;
        default:               return RGB_COLOR_NONE;
    }
}

void update_leds(game_context *gctx) {
    if (mem_base == NULL) {
        return;
    }

    uint32_t led_line = 0;

    int red_lives = gctx->players[RED].lives;
    if (red_lives < 0) red_lives = 0;
    if (red_lives > PLAYER_MAX_LIVES) red_lives = PLAYER_MAX_LIVES;
    
    for (int i = 0; i < red_lives; i++) {
        led_line |= (1U << (31 - i));
    }

    int blue_lives = gctx->players[BLUE].lives;
    if (blue_lives < 0) blue_lives = 0;
    if (blue_lives > PLAYER_MAX_LIVES) blue_lives = PLAYER_MAX_LIVES;
    
    for (int i = 0; i < blue_lives; i++) {
        led_line |= (1U << i);
    }

    *(volatile uint32_t*)(mem_base + SPILED_REG_LED_LINE_o) = led_line;

    uint32_t red_rgb = RGB_COLOR_NONE;
    if (gctx->players[RED].has_power_up) {
        red_rgb = get_powerup_color(gctx->players[RED].active_power_up_type);
    }
    *(volatile uint32_t*)(mem_base + SPILED_REG_LED_RGB1_o) = red_rgb;

    uint32_t blue_rgb = RGB_COLOR_NONE;
    if (gctx->players[BLUE].has_power_up) {
        blue_rgb = get_powerup_color(gctx->players[BLUE].active_power_up_type);
    }
    *(volatile uint32_t*)(mem_base + SPILED_REG_LED_RGB2_o) = blue_rgb;
}