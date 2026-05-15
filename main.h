/**
 * @file main.h
 * @brief Core structures, constants, and state definitions for Space Swirls.
 */

#ifndef MAIN_H
#define MAIN_H

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

#define HEIGHT 320
#define WIDTH  480

#define NUM_OF_LEDS 32

#define PLAYER_MAX_LIVES    5
#define PLAYER_SPEED        2
#define PLAYER_SPRITE_SIZE  32

#define PROJECTILE_SPEED        5
#define PROJECTILE_COOLDOWN     1.5
#define PROJECTILE_COOLDOWN_QUICKER 0.5
#define PROJECTILE_SPRITE_SIZE  8

#define MAX_PROJECTILES    20
#define MAX_POWER_UPS       3
#define POWER_UP_SPRITE_SIZE 16
#define POWER_UP_SPAWN_TIME 8
#define POWER_UP_ACTIVATED_TIME 5

#define WHITE 0xFFFF

#define MAX_PROJECTILES 20
#define MAX_POWER_UPS 3
#define POWER_UP_SPRITE_SIZE 16
#define NUM_OF_POWER_UPS 6 

#define HIT_EFFECT_DURATION 0.5f
#define RGB565_RED_MASK     0xF800
#define RGB565_GREEN_MASK   0x07E0
#define RGB565_BLUE_MASK    0x001F
#define RED_TINT_ADD        10
#define GREEN_TINT_SUB      20
#define BLUE_TINT_SUB       20

#define POWER_UP_ANIM_SPEED 0.1f


#ifdef __APPLE__
#define clock_nanosleep(clock_id, flags, req, rem) nanosleep(req, rem)
#endif

extern const char* power_up_names[];

/**
 * @brief Represents the current high-level state of the game application.
 */
typedef enum {
    PAUSE_MENU,
    MAIN_MENU,
    PLAYING,
    GAME_OVER
} gamestate;

/**
 * @brief Enumeration of all possible power-up effects.
 */
typedef enum {
    NONE,
    QUICKER_SHOOTING,
    FASTER_MOVEMENT,
    SCATTER_SHOT,
    ADD_LIVES,
    SHIELD
} power_up_type;

/**
 * @brief Identifier for the two players.
 */
typedef enum {
    BLUE,
    RED
} player_color_type;

/**
 * @brief Basic 2D vector for positioning and velocity.
 */
typedef struct {
    float x;
    float y;
} vector2D;

/**
 * @brief Storage for pointers to static sprite data arrays.
 */
typedef struct {
    uint16_t *red_player;    int red_player_count;
    uint16_t *blue_player;   int blue_player_count;
    uint16_t *red_proj;      int red_proj_count;
    uint16_t *blue_proj;     int blue_proj_count;
    uint16_t *power_up;      int power_up_count;
} sprite_store;

/**
 * @brief Object representing a single projectile in flight.
 */
typedef struct {
    vector2D position;
    vector2D velocity;
    player_color_type aggressor;
    bool is_visible;
    int sprite_size;
    int sprite_count;
    uint16_t *sprites;
} projectile;

/**
 * @brief Comprehensive state of a player's ship.
 */
typedef struct {
    vector2D position;
    vector2D velocity;
    int  angle;
    int  knob_offset;
    int  lives;
    bool is_flying;
    bool activated_power_up;
    bool has_power_up;
    power_up_type active_power_up_type;
    float power_up_timer;
    float projectile_cooldown;
    float hit_timer; 
    player_color_type color;
    projectile shot_projectile;
    int sprite_size;
    int sprite_count;
    uint16_t *sprites; 
} player;

/**
 * @brief Collectible item that grants power-up effects.
 */
typedef struct {
    vector2D position;
    bool is_visible;
    power_up_type type;
    int sprite_size;
    int sprite_count;
    uint16_t *sprites; 
    int current_frame;     
    float animation_timer; 
} power_up;

/**
 * @brief State of a single physical knob on the MZAPO board.
 */
typedef struct {
    int  delta_rotation;
    int  absolute_position; 
    bool one_click;
    bool double_click;
} knob_state;

/**
 * @brief Aggregated state of all MZAPO hardware controls.
 */
typedef struct {
    knob_state blue_knob;
    knob_state green_knob;
    knob_state red_knob;
} hardware_input;

/**
 * @brief Global game context holding all runtime data.
 */
typedef struct {
    gamestate  state;
    player     players[2];
    power_up   power_ups[MAX_POWER_UPS];
    projectile blue_projectiles[MAX_PROJECTILES];
    projectile red_projectiles[MAX_PROJECTILES];
    hardware_input inputs;
    uint16_t  *display;
    sprite_store sprites;   
    float power_up_spawn_timer;
} game_context;

/**
 * @brief Initializes the entire game context.
 * @param gctx Pointer to the context structure to reset.
 */
void reset_game_context(game_context *gctx);

/**
 * @brief Resets a player to initial position and stats.
 * @param p Pointer to player structure.
 * @param color Assigned color for initialization.
 */
void reset_player(player *p, player_color_type color);

/**
 * @brief Resets projectile pools to initial inactive state.
 * @param p Pointer to the array of projectiles.
 * @param color Team color assigned to the projectiles.
 */
void reset_projectiles(projectile *p, player_color_type color);

/**
 * @brief Resets power-up entities to initial inactive state.
 * @param p Pointer to the power-up array.
 */
void reset_power_ups(power_up *p);

/**
 * @brief Soft-restarts the game, resetting positions and lives for a new match.
 * @param gctx Global game context.
 */
void restart_game(game_context *gctx);

#endif