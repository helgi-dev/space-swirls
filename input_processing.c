/**
 * @file input_processing.c
 * @brief Implementation of hardware input fetching and processing.
 */

#include <stdlib.h>
#include <stdio.h>

#include "main.h"
#include "main_phys.h"
#include "bounds_check.h"
#include "input_processing.h"

/**
 * @brief Processes interpreted inputs and updates player actions (movement, shooting, power-ups).
 */
void process_player_input(game_context *gctx) {
    player *blue_player = &gctx->players[BLUE];
    
    int target_angle_blue = blue_player->knob_offset + (gctx->inputs.blue_knob.absolute_position * FULL_CIRCLE) / KNOB_STEPS_PER_ROT;
    
    while (target_angle_blue >= FULL_CIRCLE) target_angle_blue -= FULL_CIRCLE;
    while (target_angle_blue < 0) target_angle_blue += FULL_CIRCLE;

    int diff_blue = target_angle_blue - blue_player->angle;
    if (diff_blue < -180) diff_blue += FULL_CIRCLE;
    if (diff_blue > 180)  diff_blue -= FULL_CIRCLE;

    if (diff_blue != 0) {
        int step = diff_blue / TURN_SMOOTHING; 
        if (step > MAX_TURN_SPEED)  step = MAX_TURN_SPEED;
        if (step < -MAX_TURN_SPEED) step = -MAX_TURN_SPEED;
        if (step == 0) step = (diff_blue > 0) ? 1 : -1; 
        blue_player->angle += step;
        check_angle(blue_player);
    }

    if (gctx->inputs.blue_knob.one_click) {
        if (!blue_player->is_flying) {
            blue_player->is_flying = true;
        } else {
            shoot_projectile(blue_player, gctx->blue_projectiles);
        }
    }

    if (gctx->inputs.blue_knob.double_click) {
        if (blue_player->has_power_up && !blue_player->activated_power_up) {
            blue_player->activated_power_up = true;
            blue_player->power_up_timer = POWER_UP_ACTIVATED_TIME;
            if (blue_player->active_power_up_type == ADD_LIVES) blue_player->lives++;
        }
    }

    player *red_player = &gctx->players[RED];
    
    int target_angle_red = red_player->knob_offset + (gctx->inputs.red_knob.absolute_position * FULL_CIRCLE) / KNOB_STEPS_PER_ROT;
    
    while (target_angle_red >= FULL_CIRCLE) target_angle_red -= FULL_CIRCLE;
    while (target_angle_red < 0) target_angle_red += FULL_CIRCLE;

    int diff_red = target_angle_red - red_player->angle;
    if (diff_red < -180) diff_red += FULL_CIRCLE;
    if (diff_red > 180)  diff_red -= FULL_CIRCLE;

    if (diff_red != 0) {
        int step = diff_red / TURN_SMOOTHING; 
        if (step > MAX_TURN_SPEED)  step = MAX_TURN_SPEED;
        if (step < -MAX_TURN_SPEED) step = -MAX_TURN_SPEED;
        if (step == 0) step = (diff_red > 0) ? 1 : -1; 
        red_player->angle += step;
        check_angle(red_player);
    }
    
    if (gctx->inputs.red_knob.one_click) {
        if (!red_player->is_flying) {
            red_player->is_flying = true;
        } else {
            shoot_projectile(red_player, gctx->red_projectiles);
        }
    }

    if (gctx->inputs.red_knob.double_click) {
        if (red_player->has_power_up && !red_player->activated_power_up) {
            red_player->activated_power_up = true;
            red_player->power_up_timer = POWER_UP_ACTIVATED_TIME;
            if (red_player->active_power_up_type == ADD_LIVES) red_player->lives++;
        }
    }

    knob_state green_knob = gctx->inputs.green_knob;
    if (green_knob.one_click) {
        gctx->state = PAUSE_MENU;
    }
}

/**
 * @brief Fetches raw hardware inputs from knobs and interprets them into clicks, double clicks, and rotation.
 */
void fetch_hardware_inputs(game_context *gctx) {
    uint32_t knobs = *(volatile uint32_t*)(mem_base + SPILED_REG_KNOBS_8BIT_o);

#ifdef EMULATOR
    bool blue_click  = (knobs >> 26) & 1;
    bool green_click = (knobs >> 25) & 1;
    bool red_click   = (knobs >> 24) & 1;
#else
    bool blue_click  = (knobs >> 24) & 1;
    bool green_click = (knobs >> 25) & 1;
    bool red_click   = (knobs >> 26) & 1;
#endif

    int current_blue  = (knobs >> 0)  & 0xFF;
    int current_green = (knobs >> 8)  & 0xFF;
    int current_red   = (knobs >> 16) & 0xFF;

    static int last_blue = -1, last_green = -1, last_red = -1;

    if (last_blue == -1) {
        last_blue = current_blue; last_green = current_green; last_red = current_red;
    }

    int d_blue = current_blue - last_blue;
    if (d_blue > (KNOB_STEPS_PER_ROT / 2 - 1)) {
        d_blue -= KNOB_STEPS_PER_ROT; 
    } else if (d_blue < -(KNOB_STEPS_PER_ROT / 2)) {
        d_blue += KNOB_STEPS_PER_ROT;
    }

    int d_green = current_green - last_green;
    if (d_green > (KNOB_STEPS_PER_ROT / 2 - 1)) {
        d_green -= KNOB_STEPS_PER_ROT; 
    } else if (d_green < -(KNOB_STEPS_PER_ROT / 2)) { 
        d_green += KNOB_STEPS_PER_ROT;
    }

    int d_red = current_red - last_red;
    if (d_red > (KNOB_STEPS_PER_ROT / 2 - 1)) {
        d_red -= KNOB_STEPS_PER_ROT; 
    } else if (d_red < -(KNOB_STEPS_PER_ROT / 2)) {
        d_red += KNOB_STEPS_PER_ROT;
    }

    gctx->inputs.blue_knob.delta_rotation  = d_blue;
    gctx->inputs.green_knob.delta_rotation = d_green;
    gctx->inputs.red_knob.delta_rotation   = d_red;
    gctx->inputs.blue_knob.absolute_position  = current_blue;
    gctx->inputs.green_knob.absolute_position = current_green;
    gctx->inputs.red_knob.absolute_position   = current_red;

    static bool b_deb = false, r_deb = false, g_deb = false;
    static int b_deb_t = 0, r_deb_t = 0, g_deb_t = 0;
    static bool last_b_deb = false, last_r_deb = false, last_g_deb = false;

    if (b_deb_t > 0) { b_deb_t--; }
    else if (blue_click != b_deb) { b_deb = blue_click; b_deb_t = 3; }
    
    if (r_deb_t > 0) { r_deb_t--; }
    else if (red_click != r_deb) { r_deb = red_click; r_deb_t = 3; }

    if (g_deb_t > 0) { g_deb_t--; }
    else if (green_click != g_deb) { g_deb = green_click; g_deb_t = 3; }

    bool b_click_now = (b_deb && !last_b_deb);
    bool r_click_now = (r_deb && !last_r_deb);
    bool g_click_now = (g_deb && !last_g_deb);

    static int b_clicks = 0, r_clicks = 0;
    static int b_timer = 0, r_timer = 0;

    gctx->inputs.blue_knob.double_click = false;
    gctx->inputs.blue_knob.one_click = false;

    bool b_has_powerup = gctx->players[BLUE].has_power_up && !gctx->players[BLUE].activated_power_up;

    if (b_click_now) {
        if (!b_has_powerup) {
            gctx->inputs.blue_knob.one_click = true;
            b_clicks = 0;
        } else {
            b_clicks++;
            b_timer = 0;
        }
    }

    if (b_clicks > 0) {
        b_timer++;
        if (b_clicks >= 2) {
            gctx->inputs.blue_knob.double_click = true;
            gctx->inputs.blue_knob.one_click = false;
            b_clicks = 0;
        } else if (b_timer > 30) {
            gctx->inputs.blue_knob.one_click = true;
            gctx->inputs.blue_knob.double_click = false;
            b_clicks = 0;
        }
    }

    gctx->inputs.red_knob.double_click = false;
    gctx->inputs.red_knob.one_click = false;

    bool r_has_powerup = gctx->players[RED].has_power_up && !gctx->players[RED].activated_power_up;

    if (r_click_now) {
        if (!r_has_powerup) {
            gctx->inputs.red_knob.one_click = true;
            r_clicks = 0;
        } else {
            r_clicks++;
            r_timer = 0;
        }
    }

    if (r_clicks > 0) {
        r_timer++;
        if (r_clicks >= 2) {
            gctx->inputs.red_knob.double_click = true;
            gctx->inputs.red_knob.one_click = false;
            r_clicks = 0;
        } else if (r_timer > 30) {
            gctx->inputs.red_knob.one_click = true;
            gctx->inputs.red_knob.double_click = false;

            r_clicks = 0;
        }
    }

    gctx->inputs.green_knob.one_click = g_click_now;

    last_blue = current_blue; last_green = current_green; last_red = current_red;
    
    last_b_deb = b_deb;
    last_r_deb = r_deb;
    last_g_deb = g_deb;
}