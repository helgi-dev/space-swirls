/**
 * @file main_phys.c
 * @brief Implementation of game physics, movement, and power-up generation.
 */

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>

#include "main_phys.h"
#include "bounds_check.h"
#include "collision_logic.h"
#include "main.h"

/** @brief Precomputed cosine table for 10-degree increments. */
const float cos_table[36] = {
     1.0000f,  0.9848f,  0.9397f,  0.8660f,  0.7660f,  0.6428f,  
     0.5000f,  0.3420f,  0.1736f,  0.0000f, -0.1736f, -0.3420f,  
    -0.5000f, -0.6428f, -0.7660f, -0.8660f, -0.9397f, -0.9848f,  
    -1.0000f, -0.9848f, -0.9397f, -0.8660f, -0.7660f, -0.6428f,  
    -0.5000f, -0.3420f, -0.1736f,  0.0000f,  0.1736f,  0.3420f,  
     0.5000f,  0.6428f,  0.7660f,  0.8660f,  0.9397f,  0.9848f   
};

/** @brief Precomputed sine table for 10-degree increments. */
const float sin_table[36] = {
     0.0000f,  0.1736f,  0.3420f,  0.5000f,  0.6428f,  0.7660f,  
     0.8660f,  0.9397f,  0.9848f,  1.0000f,  0.9848f,  0.9397f,  
     0.8660f,  0.7660f,  0.6428f,  0.5000f,  0.3420f,  0.1736f,  
     0.0000f, -0.1736f, -0.3420f, -0.5000f, -0.6428f, -0.7660f,  
    -0.8660f, -0.9397f, -0.9848f, -1.0000f, -0.9848f, -0.9397f,  
    -0.8660f, -0.7660f, -0.6428f, -0.5000f, -0.3420f, -0.1736f   
};

/**
 * @brief Updates the physical position and timers for a player.
 */
void update_player_physics(player *p) {
    float speed = p->is_flying ? PLAYER_SPEED : 0.0f;

    if (p->activated_power_up && p->has_power_up && p->active_power_up_type == FASTER_MOVEMENT) {
        speed *= 2.0f;
    }

    if (p->activated_power_up && p->power_up_timer > 0.0f) {
        p->power_up_timer -= 0.033f;
        
        if (p->power_up_timer <= 0.0f) {
            if (p->active_power_up_type == ADD_LIVES) {
                p->lives--;
            }
            p->has_power_up = false;
            p->activated_power_up = false;
            p->active_power_up_type = NONE;
        }
    }

    if (p->hit_timer > 0.0f) { 
        p->hit_timer -= 0.033f;
    }

    p->velocity.x = calculate_vx(p, speed);
    p->velocity.y = calculate_vy(p, speed);

    p->position.x += p->velocity.x;
    p->position.y += p->velocity.y;

    check_bounds_player(p);

    if (p->projectile_cooldown > 0.0f) {
        p->projectile_cooldown -= 0.033f;
    }
}

/**
 * @brief Updates power-up spawning logic and animations.
 */
void update_power_ups(game_context *gctx) {
    power_up *p_up = &gctx->power_ups[0];

    if (!p_up->is_visible) {
        if (gctx->power_up_spawn_timer > 0.0f) {
            gctx->power_up_spawn_timer -= 0.033f;
        } else {
            generate_power_ups(p_up, &gctx->players[RED], &gctx->players[BLUE]);
        }
    } else {
        if (p_up->sprite_count > 0) {
            p_up->animation_timer += 0.033f;
            if (p_up->animation_timer >= POWER_UP_ANIM_SPEED) {
                p_up->animation_timer = 0.0f;
                p_up->current_frame = (p_up->current_frame + 1) % p_up->sprite_count;
            }
        }
    }
}

/**
 * @brief Updates the positions of all active projectiles in an array.
 */
void update_projectiles_physics(projectile *proj_array) {
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (!proj_array[i].is_visible) continue;
        
        proj_array[i].position.x += proj_array[i].velocity.x;
        proj_array[i].position.y += proj_array[i].velocity.y;
        
        if (check_bounds_projectile(&proj_array[i]) == EXIT_FAILURE) {
            proj_array[i].is_visible = false;
        }
    }
}

/**
 * @brief Handles the creation of a new projectile from a player.
 */
void shoot_projectile(player *p, projectile *proj_array) {
    if (p->projectile_cooldown > 0.0f) {
        return;
    }

    int shots_to_fire = 1;
    int angle_step = 0;

    if (p->activated_power_up && p->active_power_up_type == SCATTER_SHOT) {
        shots_to_fire = 8;
        angle_step = FULL_CIRCLE / 8;
    }

    int current_angle = p->angle;
    int original_angle = p->angle; 

    for (int s = 0; s < shots_to_fire; s++) {
        for (int i = 0; i < MAX_PROJECTILES; i++) {
            if (!proj_array[i].is_visible) {
                proj_array[i].is_visible = true;

                p->angle = current_angle;
                check_angle(p);
                
                proj_array[i].velocity.x = calculate_vx(p, PROJECTILE_SPEED);
                proj_array[i].velocity.y = calculate_vy(p, PROJECTILE_SPEED);
                proj_array[i].position.x = p->position.x + (PLAYER_SPRITE_SIZE / 2 - PROJECTILE_SPRITE_SIZE / 2);
                proj_array[i].position.y = p->position.y + (PLAYER_SPRITE_SIZE / 2 - PROJECTILE_SPRITE_SIZE / 2);

                break;
            }
        }
        current_angle += angle_step;
    }
    p->angle = original_angle;
    
    if (p->activated_power_up && p->active_power_up_type == QUICKER_SHOOTING) {
        p->projectile_cooldown = PROJECTILE_COOLDOWN_QUICKER;
    } else {
        p->projectile_cooldown = PROJECTILE_COOLDOWN;
    }
}

/**
 * @brief Calculates the X-axis velocity based on player's angle and speed.
 */
float calculate_vx(player *p, float speed) {
    int phys_angle = p->angle - 90;
    if (phys_angle < 0) phys_angle += FULL_CIRCLE;
    return speed * cos_table[get_angle_index(phys_angle)];
}

/**
 * @brief Calculates the Y-axis velocity based on player's angle and speed.
 */
float calculate_vy(player *p, float speed) {
    int phys_angle = p->angle - 90;
    if (phys_angle < 0) phys_angle += FULL_CIRCLE;
    return speed * sin_table[get_angle_index(phys_angle)];
}

/**
 * @brief Converts a 360-degree angle into an index for the trig tables.
 */
int get_angle_index(int angle) {
    return (angle / 10);
}

/**
 * @brief Spawns a new power-up at a safe distance from both players.
 */
void generate_power_ups(power_up *power_up, player *player1, player *player2) {
    if (power_up->is_visible) {
        return;
    }
    
    float safe_distance = 50.0;
    vector2D generated_position;
    bool safe_position = false;
    power_up->type = rand() % (NUM_OF_POWER_UPS - 1) + 1;

    int emergency_break = 0;

    while (!safe_position) {
        generated_position.x = (float)(rand() % WIDTH);
        generated_position.y = (float)(rand() % HEIGHT);

        if (!check_circle_collision(generated_position, POWER_UP_SPRITE_SIZE / 2,
            player1->position, safe_distance) &&
            !check_circle_collision(generated_position, POWER_UP_SPRITE_SIZE / 2,
            player2->position, safe_distance)) {
                safe_position = true;
        }
        emergency_break++;
    }

    power_up->position.x = generated_position.x;
    power_up->position.y = generated_position.y;
    power_up->sprites = gctx->sprites.power_up;
    power_up->sprite_count = gctx->sprites.power_up_count;
    power_up->sprite_size = POWER_UP_SPRITE_SIZE;

    power_up->current_frame = 0;      
    power_up->animation_timer = 0.0f; 

    power_up->is_visible = true;   
}
