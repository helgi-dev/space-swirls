#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>

#include "main_phys.h"

const float cos_table[36] = {
     1.0000f,  0.9848f,  0.9397f,  0.8660f,  0.7660f,  0.6428f,  
     0.5000f,  0.3420f,  0.1736f,  0.0000f, -0.1736f, -0.3420f,  
    -0.5000f, -0.6428f, -0.7660f, -0.8660f, -0.9397f, -0.9848f,  
    -1.0000f, -0.9848f, -0.9397f, -0.8660f, -0.7660f, -0.6428f,  
    -0.5000f, -0.3420f, -0.1736f,  0.0000f,  0.1736f,  0.3420f,  
     0.5000f,  0.6428f,  0.7660f,  0.8660f,  0.9397f,  0.9848f   
};

const float sin_table[36] = {
     0.0000f,  0.1736f,  0.3420f,  0.5000f,  0.6428f,  0.7660f,  
     0.8660f,  0.9397f,  0.9848f,  1.0000f,  0.9848f,  0.9397f,  
     0.8660f,  0.7660f,  0.6428f,  0.5000f,  0.3420f,  0.1736f,  
     0.0000f, -0.1736f, -0.3420f, -0.5000f, -0.6428f, -0.7660f,  
    -0.8660f, -0.9397f, -0.9848f, -1.0000f, -0.9848f, -0.9397f,  
    -0.8660f, -0.7660f, -0.6428f, -0.5000f, -0.3420f, -0.1736f   
};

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

    if (p->hit_timer > 0.0f) { // (CHANGE) Decrement hit timer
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

void update_power_ups(game_context *gctx) {
    power_up *p_up = &gctx->power_ups[0];

    if (!p_up->is_visible) {
        if (gctx->power_up_spawn_timer > 0.0f) {
            gctx->power_up_spawn_timer -= 0.033f;
        } else {
            generate_power_ups(p_up, &gctx->players[RED], &gctx->players[BLUE]);
        }
    } else {
        // (CHANGE) Animate the power-up when it is visible on screen
        if (p_up->sprite_count > 0) {
            p_up->animation_timer += 0.033f;
            if (p_up->animation_timer >= POWER_UP_ANIM_SPEED) {
                p_up->animation_timer = 0.0f;
                p_up->current_frame = (p_up->current_frame + 1) % p_up->sprite_count;
            }
        }
    }
}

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

float calculate_vx(player *p, float speed) {
    int phys_angle = p->angle - 90;
    if (phys_angle < 0) phys_angle += FULL_CIRCLE;
    return speed * cos_table[get_angle_index(phys_angle)];
}

float calculate_vy(player *p, float speed) {
    int phys_angle = p->angle - 90;
    if (phys_angle < 0) phys_angle += FULL_CIRCLE;
    return speed * sin_table[get_angle_index(phys_angle)];
}

void check_angle(player *p) {
    while (p->angle >= FULL_CIRCLE) {
        p->angle -= FULL_CIRCLE;
    }

    while (p->angle < 0) {
        p->angle += FULL_CIRCLE;
    }
}

int get_angle_index(int angle)
{
    return (angle / 10);
}

void check_bounds_player(player *p) {
    if (p->position.x >= WIDTH - p->sprite_size) {
        p->position.x = WIDTH - p->sprite_size;
    }
    if (p->position.x < 0) {
        p->position.x = 0;
    }
    if (p->position.y >= HEIGHT - p->sprite_size) {
        p->position.y = HEIGHT - p->sprite_size;
    }
    if (p->position.y < 0) {
        p->position.y = 0;
    }
}

int check_bounds_projectile(projectile *p) {
    if (p->position.x >= WIDTH || p->position.x <= 0) {
        return EXIT_FAILURE;
    }
    if (p->position.y >= HEIGHT || p->position.y <= 0) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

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
                    p_blue->hit_timer = HIT_EFFECT_DURATION; // (CHANGE) Trigger hit effect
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
                    p_red->hit_timer = HIT_EFFECT_DURATION; // (CHANGE) Trigger hit effect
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

    power_up->current_frame = 0;      // (CHANGE) Start animation from the first frame
    power_up->animation_timer = 0.0f; // (CHANGE) Reset timer

    power_up->is_visible = true;   
}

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

void fetch_hardware_inputs(game_context *gctx) {
    uint32_t knobs = *(volatile uint32_t*)(mem_base + SPILED_REG_KNOBS_8BIT_o);

    bool red_click   = (knobs >> 24) & 1;
    bool green_click = (knobs >> 25) & 1;
    bool blue_click  = (knobs >> 26) & 1;

    int current_blue  = (knobs >> 0)  & 0xFF;
    int current_green = (knobs >> 8)  & 0xFF;
    int current_red   = (knobs >> 16) & 0xFF;

    static int last_blue = -1, last_green = -1, last_red = -1;
    static bool last_b_btn = false, last_g_btn = false, last_r_btn = false;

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