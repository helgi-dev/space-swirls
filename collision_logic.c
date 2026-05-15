/**
 * @file collision_logic.c
 * @brief Implementation of collision detection logic.
 */

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>

#include "main_phys.h"
#include "collision_logic.h"
#include "main.h"

/**
 * @brief Checks if two circular areas overlap.
 */
bool check_circle_collision(vector2D pos1, float rad1,
    vector2D pos2, float rad2) {
    if (((pos1.x - pos2.x) * (pos1.x - pos2.x) +
    (pos1.y - pos2.y) * (pos1.y - pos2.y))
        < ((rad1 + rad2) * (rad1 + rad2))
    ) {
        return true;
    } else {
        return false;
    }
}

/**
 * @brief Checks and resolves all game collisions (projectiles, power-ups, players).
 */
void check_all_collisions(game_context *gctx) {
    player *p_red = &gctx->players[RED];
    player *p_blue = &gctx->players[BLUE];

    vector2D blue_center = {p_blue->position.x + p_blue->sprite_size / 2.0f, 
                            p_blue->position.y + p_blue->sprite_size / 2.0f};
    vector2D red_center  = {p_red->position.x + p_red->sprite_size / 2.0f, 
                            p_red->position.y + p_red->sprite_size / 2.0f};

    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (gctx->red_projectiles[i].is_visible) {
            vector2D proj_center = {
                gctx->red_projectiles[i].position.x + gctx->red_projectiles[i].sprite_size / 2.0f,
                gctx->red_projectiles[i].position.y + gctx->red_projectiles[i].sprite_size / 2.0f
            };
            if (check_circle_collision(
                    proj_center, gctx->red_projectiles[i].sprite_size / 2.0f,
                    blue_center, p_blue->sprite_size / 2.0f)) 
            {
                gctx->red_projectiles[i].is_visible = false;

                bool has_shield = (p_blue->activated_power_up && p_blue->active_power_up_type == SHIELD);
                if (!has_shield) {
                    p_blue->lives--;
                    p_blue->hit_timer = HIT_EFFECT_DURATION; 
                    if (p_blue->lives <= 0) gctx->state = GAME_OVER;
                }
            }
        }
    }

    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (gctx->blue_projectiles[i].is_visible) {
            vector2D proj_center = {
                gctx->blue_projectiles[i].position.x + gctx->blue_projectiles[i].sprite_size / 2.0f,
                gctx->blue_projectiles[i].position.y + gctx->blue_projectiles[i].sprite_size / 2.0f
            };
            if (check_circle_collision(
                    proj_center, gctx->blue_projectiles[i].sprite_size / 2.0f,
                    red_center, p_red->sprite_size / 2.0f)) 
            {
                gctx->blue_projectiles[i].is_visible = false;

                bool has_shield = (p_red->activated_power_up && p_red->active_power_up_type == SHIELD);
                if (!has_shield) {
                    p_red->lives--;
                    p_red->hit_timer = HIT_EFFECT_DURATION; 
                    if (p_red->lives <= 0) gctx->state = GAME_OVER;
                }
            }
        }
    }

    if (check_circle_collision(blue_center, p_blue->sprite_size / 2.0f, gctx->power_ups->position, gctx->power_ups->sprite_size / 2.0f)) {
            if (!p_blue->has_power_up) {
                gctx->power_ups->is_visible = false;
                
                p_blue->has_power_up = true;
                p_blue->activated_power_up = false; 
                p_blue->active_power_up_type = gctx->power_ups->type;
                
                gctx->power_up_spawn_timer = POWER_UP_SPAWN_TIME; 
            }
    } else if (check_circle_collision(red_center, p_red->sprite_size / 2.0f, gctx->power_ups->position, gctx->power_ups->sprite_size / 2.0f)) {
            if (!p_red->has_power_up) {
                gctx->power_ups->is_visible = false;
                p_red->has_power_up = true;
                p_red->activated_power_up = false;
                p_red->active_power_up_type = gctx->power_ups->type;
                gctx->power_up_spawn_timer = POWER_UP_SPAWN_TIME;
            }
        }
}