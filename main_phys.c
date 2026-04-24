#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>

#include "main.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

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
#define THRUST 0.5
#define FRICTION 0.95

float calculate_vx(player *p, float current_thrust);
float calculate_vy(player *p, float current_thrust);

int main(int argv, char *argc) {
    return 0;
}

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
    if (!p->shot_projectile.is_visible) {
        return;
    }
    p->shot_projectile.is_visible = true;
    p->shot_projectile.velocity.x = calculate_vx(p, PROJECTILE_SPEED);
    p->shot_projectile.velocity.y = calculate_vy(p, PROJECTILE_SPEED);
    p->shot_projectile.position.x = p->shot_projectile.velocity.x;
    p->shot_projectile.position.y = p->shot_projectile.velocity.y;
}

float calculate_vx(player *p, float speed) {
    check_angle_index(p);
    return speed * cos_table[p->angle_index];
}

float calculate_vy(player *p, float speed) {
    check_angle_bounds(p);
    return speed * sin_table[p->angle_index];
}

void check_angle_index(player *p) {
    while (p->angle_index > 35) {
        p->angle_index -= 36;
    }

    while (p->angle_index < 0) {
        p->angle_index += 36;
    }
}

void check_bounds_player(player *p) {
    if (p->position.x >= WIDTH) {
        p->position.x = WIDTH;
    }
    if (p->position.x < 0) {
        p->position.x = 0;
    }
    if (p->position.y >= HEIGHT) {
        p->position.x = HEIGHT;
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
