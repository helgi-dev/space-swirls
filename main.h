#include <stdbool.h>

#define HEIGHT 320
#define WIDTH 480

#define NUM_OF_LEDS 32
#define PLAYER_SPEED_STRAIGHT 5
#define PLAYER_SPEED_ROTATING 5
#define PROJECTILE_SPEED 5

#define WHITE 0xFFFF

#ifdef __APPLE__
    /* Na macOS neexistuje clock_nanosleep -> standardni nanosleep */
    #define clock_nanosleep(clock_id, flags, req, rem) nanosleep(req, rem)
#endif

typedef enum {
    PAUSE_MENU,
    MAIN_MENU,
    PLAYING,
} gamestate;

typedef enum {
    QUICKER_SHOOTING,
    FASTER_MOVEMENT,
    SCATTER_SHOT,
    ADD_LIVES,
    SHIELD,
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
    bool is_visible;
    power_up_type type;
} power_up;

typedef struct {
    knob_state blue_knob;
    knob_state green_knob;
    knob_state red_knob; 
} hardware_input;

typedef struct {
    int delta_rotation;
    bool one_click;
    bool double_click;
} knob_state;
