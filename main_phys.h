/**
 * @file main_phys.h
 * @brief Game physics engine including movement, physics updates, and trigonometry.
 */

#ifndef MAIN_PHYS
#define MAIN_PHYS

#include "main.h"
#include "mzapo_regs.h"
#include "main_visuals.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define FRICTION 0.95
#define FULL_CIRCLE 360

#define MAX_TURN_SPEED     12
#define TURN_SMOOTHING      2
#define KNOB_STEPS_PER_ROT 256

/** @brief Precomputed cosine table for 10-degree increments. */
extern const float cos_table[36];
/** @brief Precomputed sine table for 10-degree increments. */
extern const float sin_table[36];

/**
 * @brief Updates the physical position and timers for a player.
 * @param p Pointer to the player structure.
 */
void update_player_physics(player *p);

/**
 * @brief Updates the positions of all active projectiles in an array.
 * @param proj_array Pointer to the array of projectiles.
 */
void update_projectiles_physics(projectile *proj_array);

/**
 * @brief Handles the creation of a new projectile from a player.
 * @param p Pointer to the player shooting the projectile.
 * @param proj_array Pointer to the array where the projectile will be added.
 */
void shoot_projectile(player *p, projectile *proj_array);

/**
 * @brief Calculates the X-axis velocity based on player's angle and speed.
 * @param p Pointer to the player structure.
 * @param speed The current speed magnitude.
 * @return The calculated X velocity.
 */
float calculate_vx(player *p, float speed);

/**
 * @brief Calculates the Y-axis velocity based on player's angle and speed.
 * @param p Pointer to the player structure.
 * @param speed The current speed magnitude.
 * @return The calculated Y velocity.
 */
float calculate_vy(player *p, float speed);

/**
 * @brief Converts a 360-degree angle into an index for the trig tables.
 * @param angle The angle in degrees.
 * @return The corresponding index (0-35).
 */
int get_angle_index(int angle);

/**
 * @brief Spawns a new power-up at a safe distance from both players.
 * @param power_up Pointer to the power-up to generate.
 * @param player1 Pointer to the first player.
 * @param player2 Pointer to the second player.
 */
void generate_power_ups(power_up *power_up, player *player1, player *player2);

/**
 * @brief Updates power-up spawning logic and animations.
 * @param gctx Pointer to the global game context.
 */
void update_power_ups(game_context *gctx);


#endif