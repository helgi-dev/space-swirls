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

// (CHANGE) Added constants for hit effect color manipulation
#define HIT_EFFECT_DURATION 0.5f
#define RGB565_RED_MASK     0xF800
#define RGB565_GREEN_MASK   0x07E0
#define RGB565_BLUE_MASK    0x001F
#define RED_TINT_ADD        10
#define GREEN_TINT_SUB      20
#define BLUE_TINT_SUB       20

// (CHANGE) Added animation speed for power-ups
#define POWER_UP_ANIM_SPEED 0.1f

#ifdef __APPLE__
#define clock_nanosleep(clock_id, flags, req, rem) nanosleep(req, rem)
#endif

extern const char* power_up_names[];

typedef enum {
    PAUSE_MENU,
    MAIN_MENU,
    PLAYING,
    GAME_OVER
} gamestate;

typedef enum {
    NONE,
    QUICKER_SHOOTING,
    FASTER_MOVEMENT,
    SCATTER_SHOT,
    ADD_LIVES,
    SHIELD
} power_up_type;

typedef enum {
    BLUE,
    RED
} player_color_type;

typedef struct {
    float x;
    float y;
} vector2D;

typedef struct {
    uint16_t *red_player;    int red_player_count;
    uint16_t *blue_player;   int blue_player_count;
    uint16_t *red_proj;      int red_proj_count;
    uint16_t *blue_proj;     int blue_proj_count;
    uint16_t *power_up;      int power_up_count;
} sprite_store;

typedef struct {
    vector2D position;
    vector2D velocity;
    player_color_type aggressor;
    bool is_visible;
    int sprite_size;
    int sprite_count;
    uint16_t *sprites;
} projectile;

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
    float hit_timer; // (CHANGE) Added timer to track hit effect duration
    player_color_type color;
    projectile shot_projectile;
    int sprite_size;
    int sprite_count;
    uint16_t *sprites; 
} player;

typedef struct {
    vector2D position;
    bool is_visible;
    power_up_type type;
    int sprite_size;
    int sprite_count;
    uint16_t *sprites; 
    int current_frame;     // (CHANGE) Added to track current animation frame
    float animation_timer; // (CHANGE) Added to control animation speed
} power_up;

typedef struct {
    int  delta_rotation;
    int  absolute_position; 
    bool one_click;
    bool double_click;
} knob_state;

typedef struct {
    knob_state blue_knob;
    knob_state green_knob;
    knob_state red_knob;
} hardware_input;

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

void reset_game_context(game_context *gctx);
void reset_player(player *p, player_color_type color);
void reset_projectiles(projectile *p, player_color_type color);
void reset_power_ups(power_up *p);
void restart_game(game_context *gctx);

#endif