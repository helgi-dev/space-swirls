/**
 * @file main.c
 * @brief Entry point, main game loop, and memory initialization.
 */

#include "main.h"
#include "main_visuals.h"
#include "main_phys.h"
#include "menus_handling.h"
#include "led_handling.h" 
#include "input_processing.h"
#include "collision_logic.h"
#include <time.h>
#include <string.h> 
#include <unistd.h> 

/**
 * @brief Main entry point of the game.
 *
 * @param argc Argument count.
 * @param argv Argument vector.
 * @return int Returns 0 on successful execution.
 */
int main(int argc, char const *argv[]) {
    srand(time(NULL));
    
    game_context gctx;
    memset(&gctx, 0, sizeof(game_context)); 
    
    reset_game_context(&gctx);

    load_all(); 

    #ifdef EMULATOR
    sleep(1);
    #endif
    
    fetch_hardware_inputs(&gctx);
    restart_game(&gctx);
    
    gctx.state = MAIN_MENU; 

    struct timespec loop_delay = {.tv_sec = 0, .tv_nsec = 33 * 1000 * 1000};

    while (1) {
        fetch_hardware_inputs(&gctx);
        if (gctx.state == PLAYING) {
            
            process_player_input(&gctx);

            update_player_physics(&gctx.players[RED]);
            update_player_physics(&gctx.players[BLUE]);
            
            update_projectiles_physics(gctx.red_projectiles);
            update_projectiles_physics(gctx.blue_projectiles);
            update_power_ups(&gctx);
            
            check_all_collisions(&gctx);
        } else if (gctx.state == PAUSE_MENU) {
            handle_pause_menu_input(&gctx.inputs, &gctx);
        } else if (gctx.state == MAIN_MENU) {
            handle_main_menu_input(&gctx.inputs, &gctx);
        } else if (gctx.state == GAME_OVER) {
            handle_game_over_menu_input(&gctx.inputs, &gctx);
        }
        
        render_and_draw_all();
        update_leds(&gctx); 
        
        clock_nanosleep(CLOCK_MONOTONIC, 0, &loop_delay, NULL);
    }
    return 0;
}

/**
 * @brief Fully zeroes out and re-initializes the game context safely, allocating display buffers.
 */
void reset_game_context(game_context *gctx) {
    gctx->state   = MAIN_MENU;
    gctx->display = NULL;
    memset(&gctx->sprites, 0, sizeof(sprite_store));

    reset_player(&gctx->players[RED], RED);
    reset_player(&gctx->players[BLUE], BLUE);
    reset_projectiles(gctx->blue_projectiles, BLUE);
    reset_projectiles(gctx->blue_projectiles, BLUE);
    reset_projectiles(gctx->red_projectiles,  RED);
    reset_power_ups(gctx->power_ups);
    gctx->power_up_spawn_timer = 0;

    init_visuals(gctx);

    gctx->display = malloc(sizeof(uint16_t) * WIDTH * HEIGHT);
    if (gctx->display == NULL) {
        fprintf(stderr, "(ERROR) malloc failed for display buffer\n");
        exit(1);
    }
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        gctx->display[i] = BACKGROUND_COLOR;
    }
}

/**
 * @brief Resets a player's physics, position, and power-up states back to defaults.
 */
void reset_player(player *p, player_color_type color) {
    if (color == RED) {
        p->position = (vector2D){.x = WIDTH  * 1 / 3, .y = HEIGHT * 1 / 2};
        p->velocity = (vector2D){.x = -PLAYER_SPEED,  .y = 0};
        p->angle          = 270;
    } else {
        p->position = (vector2D){.x = WIDTH  * 2 / 3, .y = HEIGHT * 1 / 2};
        p->velocity = (vector2D){.x =  PLAYER_SPEED,  .y = 0};
        p->angle          = 90;
    }
    p->knob_offset = 0;
    p->lives                = PLAYER_MAX_LIVES;
    p->is_flying            = false;
    p->activated_power_up   = false;
    p->has_power_up         = false;
    p->active_power_up_type = NONE;
    p->power_up_timer       = 0;
    p->projectile_cooldown  = PROJECTILE_COOLDOWN;
    p->hit_timer            = 0.0f;
    p->color                = color;
    p->sprite_size          = PLAYER_SPRITE_SIZE;
    if (p->sprites == NULL) {
        p->sprite_count         = 0;
        p->sprites              = NULL;  
    }
    p->shot_projectile.is_visible = false;
    p->shot_projectile.sprite_size = PROJECTILE_SPRITE_SIZE;
}

/**
 * @brief Deactivates and hides all projectiles inside a player's projectile pool.
 */
void reset_projectiles(projectile *p, player_color_type color) {
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        p[i].aggressor    = color;
        p[i].is_visible   = false;
        p[i].position     = (vector2D){.x = 0, .y = 0};
        p[i].velocity     = (vector2D){.x = 0, .y = 0};
        p[i].sprite_size  = PROJECTILE_SPRITE_SIZE;
        if (p[i].sprites == NULL) {
            p[i].sprite_count = 0;
            p[i].sprites      = NULL;  
        }  
    }
}

/**
 * @brief Deactivates and hides all game power-up entities.
 */
void reset_power_ups(power_up *p) {
    for (int i = 0; i < MAX_POWER_UPS; i++) {
        p[i].is_visible   = false;
        p[i].position     = (vector2D){.x = 0, .y = 0};
        p[i].sprite_size  = POWER_UP_SPRITE_SIZE;
        p[i].sprite_count = 0;  
        p[i].type         = NONE;
        p[i].current_frame = 0;      
        p[i].animation_timer = 0.0f; 
        if (p[i].sprites == NULL) {
            p[i].sprite_count = 0;
            p[i].sprites      = NULL;  
        }
    }
}

/**
 * @brief Recalibrates input offsets and restarts a new game match, shifting state to PLAYING.
 */
void restart_game(game_context *gctx) {
    reset_player(&gctx->players[RED], RED);
    reset_player(&gctx->players[BLUE], BLUE);
    reset_projectiles(gctx->red_projectiles, RED);
    reset_projectiles(gctx->blue_projectiles, BLUE);
    reset_power_ups(gctx->power_ups);

    int current_blue_knob = (gctx->inputs.blue_knob.absolute_position * FULL_CIRCLE) / KNOB_STEPS_PER_ROT;
    gctx->players[BLUE].knob_offset = gctx->players[BLUE].angle - current_blue_knob;
    int current_red_knob = (gctx->inputs.red_knob.absolute_position * FULL_CIRCLE) / KNOB_STEPS_PER_ROT;
    gctx->players[RED].knob_offset = gctx->players[RED].angle - current_red_knob;
    gctx->power_up_spawn_timer = POWER_UP_SPAWN_TIME;
    gctx->state = PLAYING;
}