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
#define THRUST 0.5;
#define FRICTION 0.95;

float calculate_vx(player *p, float current_thrust);
float calculate_vy(player *p, float current_thrust);

int main(int argv, char *argc) {
    return 0;
}

void update_player_physics(player *p) {
    float curr_thrust = THRUST;
    p->angle_index += 1;

    if (p->activated_power_up && p->has_power_up && p->active_power_up_type == FASTER_MOVEMENT) {
        curr_thrust *= 2.0f;
    }

    p->velocity.x += calculate_vx(p, curr_thrust);
    p->velocity.y += calculate_vy(p, curr_thrust);
    p->velocity.x *= FRICTION;
    p->velocity.y *= FRICTION;

    p->position.x += p->velocity.x;
    p->position.y += p->velocity.y;
}

void shoot_projectile(player *p) {
    for (size_t i = 0; i < MAX_PROJECTILES; i++) {
        if (p. {
            
        }
    }
}

float calculate_vx(player *p, float speed) {
    return speed * cos_table[p->angle_index];
}

float calculate_vy(player *p, float speed) {
    return speed * sin_table[p->angle_index];
}