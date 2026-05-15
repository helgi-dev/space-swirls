/**
 * @file bounds_check.c
 * @brief Implementation of boundary checking and angle normalization.
 */

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>

#include "main_phys.h"
#include "bounds_check.h"
#include "main.h"

/**
 * @brief Keeps the player within the screen boundaries.
 */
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

/**
 * @brief Checks if a projectile has flown out of bounds.
 */
int check_bounds_projectile(projectile *p) {
    if (p->position.x >= WIDTH || p->position.x <= 0) {
        return EXIT_FAILURE;
    }
    if (p->position.y >= HEIGHT || p->position.y <= 0) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

/**
 * @brief Normalizes the player's angle to be strictly within 0-359 degrees.
 */
void check_angle(player *p) {
    while (p->angle >= FULL_CIRCLE) {
        p->angle -= FULL_CIRCLE;
    }

    while (p->angle < 0) {
        p->angle += FULL_CIRCLE;
    }
}