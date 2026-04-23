#include <stdbool.h>

#define HEIGHT 320
#define WIDTH 480

#define NUM_OF_LEDS 32
#define PLAYER_SPEED_STRAIGHT 5
#define PLAYER_SPEED_ROTATING 5
#define PROJECTILE_SPEED 5

#define WHITE 0xFFFF

#define MAX_PROJECTILES 20
#define MAX_POWER_UPS 3

typedef enum {
    PAUSE_MENU,
    MAIN_MENU,
    PLAYING,
    GAME_OVER
} gamestate;

typedef enum {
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
    vector2D position;
    vector2D velocity;
    float angle;
    int lives;
    bool activated_power_up;
    bool has_power_up;
    power_up_type active_power_up_type;
    float power_up_timer;
    float projectile_cooldown;
} player;

typedef struct {
    vector2D position;
    vector2D velocity;  
    player_color_type aggressor;
    bool is_visible;
} projectile;

typedef struct {
    vector2D position;
    bool is_visible;
    power_up_type type;
} power_up;

typedef struct {
    int delta_rotation;
    bool one_click;
    bool double_click;
} knob_state;

typedef struct {
    knob_state blue_knob;
    knob_state green_knob;
    knob_state red_knob; 
} hardware_input;

typedef struct {
    gamestate state;
    player players[2];
    projectile projectiles[MAX_PROJECTILES];
    power_up power_ups[MAX_POWER_UPS];
    hardware_input inputs;
} game_context;
