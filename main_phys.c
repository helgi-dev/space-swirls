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
    float curr_thrust = THRUST;

    if (p->activated_power_up && p->has_power_up && p->active_power_up_type == FASTER_MOVEMENT) {
        curr_thrust *= 2.0f;
    }

    p->velocity.x += calculate_vx(p, curr_thrust);
    p->velocity.y += calculate_vy(p, curr_thrust);
    p->velocity.x *= FRICTION;
    p->velocity.y *= FRICTION;

    p->position.x += p->velocity.x;
    p->position.y += p->velocity.y;

    check_bounds_player(p);
}

void update_shot_projectile_physics(player *p) {
    if (!p->shot_projectile.is_visible) {
        return;
    }
    p->shot_projectile.position.x += p->shot_projectile.velocity.x;
    p->shot_projectile.position.y += p->shot_projectile.velocity.y;
    if (check_bounds_projectile(&p->shot_projectile) == EXIT_FAILURE) {
        p->shot_projectile.is_visible = false;
    }
}

void shoot_projectile(player *p) {
    if (p->shot_projectile.is_visible) {
        return;
    }
    p->shot_projectile.is_visible = true;
    p->shot_projectile.velocity.x = calculate_vx(p, PROJECTILE_SPEED);
    p->shot_projectile.velocity.y = calculate_vy(p, PROJECTILE_SPEED);
    p->shot_projectile.position.x = p->position.x + 0.5;
    p->shot_projectile.position.y = p->position.y + 0.5;
}

float calculate_vx(player *p, float speed) {
    check_angle(p);
    return speed * cos_table[get_angle_index(p->angle)];
}

float calculate_vy(player *p, float speed) {
    check_angle(p);
    return speed * sin_table[get_angle_index(p->angle)];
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
    
    return (angle / 36);
}

void check_bounds_player(player *p) {
    if (p->position.x >= WIDTH) {
        p->position.x = WIDTH;
    }
    if (p->position.x < 0) {
        p->position.x = 0;
    }
    if (p->position.y >= HEIGHT) {
        p->position.y = HEIGHT;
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
    
    //BLUE PLAYER
    player *blue_player = &gctx->players[BLUE];
    blue_player->angle_index += gctx->inputs.blue_knob.delta_rotation;
    check_angle_index(blue_player);

    if (gctx->inputs.blue_knob.one_click) {
        shoot_projectile(&blue_player);
    }

    //RED PLAYER
    player *red_player = &gctx->players[RED];
    red_player->angle_index += gctx->inputs.red_knob.delta_rotation;
    check_angle_index(red_player);
    
    if (gctx->inputs.red_knob.one_click) {
        shoot_projectile(&red_player);
    }

    //GREEN KNOB
    knob_state green_knob = gctx->inputs.green_knob;
    if (green_knob.one_click) {
        gctx->state =PAUSE_MENU;
    }
}
