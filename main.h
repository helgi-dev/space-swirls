#ifndef MAIN_H
#define MAIN_H

#include <stdbool.h>

#define HEIGHT 320
#define WIDTH 480

#define NUM_OF_LEDS 32

#define PLAYER_MAX_LIVES 8
#define PLAYER_SPEED 5
#define PLAYER_SPRITE_SIZE 16


#define PROJECTILE_SPEED 5
#define PROJECTILE_COOLDOWN 0.5
#define PROJECTILE_SPRITE_SIZE 4

#define WHITE 0xFFFF

#define MAX_PROJECTILES 20
#define MAX_POWER_UPS 3
#define POWER_UP_SPRITE_SIZE 8
#define NUM_OF_POWER_UPS 6 //edit if power up types change

#ifdef __APPLE__
/* Na macOS neexistuje clock_nanosleep -> standardni nanosleep */
#define clock_nanosleep(clock_id, flags, req, rem) nanosleep(req, rem)
#endif

typedef enum

{
    PAUSE_MENU,
    MAIN_MENU,
    PLAYING,
    GAME_OVER
} gamestate;

typedef enum
{
    NONE,
    QUICKER_SHOOTING,
    FASTER_MOVEMENT,
    SCATTER_SHOT,
    ADD_LIVES,
    SHIELD
} power_up_type;

typedef enum
{
    BLUE,
    RED
} player_color_type;

typedef struct
{
    float x;
    float y;
} vector2D;

typedef struct
{
    vector2D position;
    vector2D velocity;
    player_color_type aggressor;
    bool is_visible;
    int sprite_size;
} projectile;

typedef struct
{
    vector2D position;
    vector2D velocity;
    int angle_index;
    int lives;
    bool activated_power_up;
    bool has_power_up;
    power_up_type active_power_up_type;
    float power_up_timer;
    float projectile_cooldown;
    player_color_type color;
    projectile shot_projectile;
    int sprite_size;
} player;

typedef struct
{
    vector2D position;
    bool is_visible;
    power_up_type type;
    int sprite_size;
} power_up;

typedef struct
{
    int delta_rotation;
    bool one_click;
    bool double_click;
} knob_state;

typedef struct
{
    knob_state blue_knob;
    knob_state green_knob;
    knob_state red_knob;
} hardware_input;

typedef struct
{
    gamestate state;
    player players[2];
    power_up power_ups[10]; // TODO: figure out ideal number for power_up pool
    projectile blue_projectiles[MAX_PROJECTILES];
    projectile red_projectiles[MAX_PROJECTILES];
    hardware_input inputs;
} game_context;

void reset_player(player *p, player_color_type color);
void reset_projectiles(projectile *p, player_color_type color);

#endif //MAIN_H