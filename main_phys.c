#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>

#include "main.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define THRUST 0.5;
#define FRICTION 0.95;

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
}

void shoot_projectile(player *p) {
    for (size_t i = 0; i < MAX_PROJECTILES; i++) {
        if (p. {
            
        }
    }
}

float calculate_vx(player *p, float speed) {
    return speed * cos(p->angle * (M_PI / 180.0f));
}

float calculate_vy(player *p, float speed) {
    return speed * sin(p->angle * (M_PI / 180.0f));
}