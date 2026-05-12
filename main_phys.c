#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>

#include "main_phys.h"

const float cos_table[36] = {
     1.0000f,  0.9848f,  0.9397f,  0.8660f,  0.7660f,  0.6428f,  //   0° -  50°
     0.5000f,  0.3420f,  0.1736f,  0.0000f, -0.1736f, -0.3420f,  //  60° - 110°
    -0.5000f, -0.6428f, -0.7660f, -0.8660f, -0.9397f, -0.9848f,  // 120° - 170°
    -1.0000f, -0.9848f, -0.9397f, -0.8660f, -0.7660f, -0.6428f,  // 180° - 230°
    -0.5000f, -0.3420f, -0.1736f,  0.0000f,  0.1736f,  0.3420f,  // 240° - 290°
     0.5000f,  0.6428f,  0.7660f,  0.8660f,  0.9397f,  0.9848f   // 300° - 350°
};

const float sin_table[36] = {
     0.0000f,  0.1736f,  0.3420f,  0.5000f,  0.6428f,  0.7660f,  //   0° -  50°
     0.8660f,  0.9397f,  0.9848f,  1.0000f,  0.9848f,  0.9397f,  //  60° - 110°
     0.8660f,  0.7660f,  0.6428f,  0.5000f,  0.3420f,  0.1736f,  // 120° - 170°
     0.0000f, -0.1736f, -0.3420f, -0.5000f, -0.6428f, -0.7660f,  // 180° - 230°
    -0.8660f, -0.9397f, -0.9848f, -1.0000f, -0.9848f, -0.9397f,  // 240° - 290°
    -0.8660f, -0.7660f, -0.6428f, -0.5000f, -0.3420f, -0.1736f   // 300° - 350°
};

void update_player_physics(player *p) {
    float speed = p->is_flying ? PLAYER_SPEED : 0.0f;

    if (p->activated_power_up && p->has_power_up && p->active_power_up_type == FASTER_MOVEMENT) {
        speed *= 2.0f;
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
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (!proj_array[i].is_visible) {
            proj_array[i].is_visible = true;
            p->projectile_cooldown = PROJECTILE_COOLDOWN;
            
            proj_array[i].velocity.x = calculate_vx(p, PROJECTILE_SPEED);
            proj_array[i].velocity.y = calculate_vy(p, PROJECTILE_SPEED);
            proj_array[i].position.x = p->position.x + (PLAYER_SPRITE_SIZE / 2 - PROJECTILE_SPRITE_SIZE / 2);
            proj_array[i].position.y = p->position.y + (PLAYER_SPRITE_SIZE / 2 - PROJECTILE_SPRITE_SIZE / 2);
            break;
        }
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

    // RED PROJECTILE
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
                p_blue->lives--;
                if (p_blue->lives <= 0) gctx->state = GAME_OVER;
            }
        }
    }

    // BLUE PROJECTILE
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
                p_red->lives--;
                if (p_red->lives <= 0) gctx->state = GAME_OVER;
            }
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

    while (!safe_position) {
        //TODO: After adding obstacles/walls etc., edit while
        generated_position.x = (float)(rand() % WIDTH);
        generated_position.y = (float)(rand() % HEIGHT);

        if (!check_circle_collision(generated_position, POWER_UP_SPRITE_SIZE / 2,
            player1->position, safe_distance) &&
            !check_circle_collision(generated_position, POWER_UP_SPRITE_SIZE / 2,
            player2->position, safe_distance)) {
                safe_position = true;
        }
    }

    power_up->position.x = generated_position.x;
    power_up->position.y = generated_position.y;

    power_up->is_visible = true;   
}

void process_player_input(game_context *gctx) {
    
    // BLUE PLAYER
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

    // RED PLAYER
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

    // GREEN KNOB
    knob_state green_knob = gctx->inputs.green_knob;
    if (green_knob.one_click) {
        gctx->state = PAUSE_MENU;
    }
}

void fetch_hardware_inputs(game_context *gctx) {
    // 1. reading 32 bit register for knobs
    uint32_t knobs = *(volatile uint32_t*)(mem_base + SPILED_REG_KNOBS_8BIT_o);

    // 2. parsing register data
    bool red_click   = (knobs >> 24) & 1;
    bool green_click = (knobs >> 25) & 1;
    bool blue_click  = (knobs >> 26) & 1;

    int current_blue  = (knobs >> 0)  & 0xFF;
    int current_green = (knobs >> 8)  & 0xFF;
    int current_red   = (knobs >> 16) & 0xFF;

    // 3. last frame
    static int last_blue = -1, last_green = -1, last_red = -1;
    static bool last_b_btn = false, last_g_btn = false, last_r_btn = false;

    //INIT
    if (last_blue == -1) {
        last_blue = current_blue; last_green = current_green; last_red = current_red;
    }

    // 4. count delta rotation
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

    // 5. one click logic
    gctx->inputs.blue_knob.one_click  = (blue_click && !last_b_btn);
    gctx->inputs.green_knob.one_click = (green_click && !last_g_btn);
    gctx->inputs.red_knob.one_click   = (red_click && !last_r_btn);

    // 6. curr state
    last_blue = current_blue; last_green = current_green; last_red = current_red;
    last_b_btn = blue_click; last_g_btn = green_click; last_r_btn = red_click;
}