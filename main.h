/*

int main(void) {
    // Initialize hardware (LCD, LED, Knobs, Serial)
    init_hardware();

    game_context context = {
        .state = MAIN_MENU,
        // (CHANGE) no... initialize players and structures to default state
    };

    while (context.state != GAME_OVER) {
        float dt = get_delta_time();

        // 1. Process inputs and update game state
        game_update(&context, dt);

        // 2. Render to hardware (LCD + LEDs)
        game_render(&context);
    }

    return 0;
}

*/

#include <stdbool.h>

#define HEIGHT 320
#define WIDTH 480

#define NUM_OF_LEDS 32

#define PLAYER_MAX_LIVES 8
#define PLAYER_SPEED_STRAIGHT 5
#define PLAYER_SPEED_ROTATING 5

#define PROJECTILE_SPEED 5
#define PROJECTILE_COOLDOWN 0.5

#define WHITE 0xFFFF

#define MAX_PROJECTILES 20
#define MAX_POWER_UPS 3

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
    float angle;
    int lives;
    bool activated_power_up;
    bool has_power_up;
    power_up_type active_power_up_type;
    float power_up_timer;
    float projectile_cooldown;
    player_color_type color;
} player;

typedef struct
{
    vector2D position;
    vector2D velocity;
    player_color_type aggressor;
    bool is_visible;
} projectile;

typedef struct
{
    vector2D position;
    bool is_visible;
    power_up_type type;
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





int main(int argc, char const *argv[])
{
    game_context gctx = {.state = MAIN_MENU};
    reset_player(&(gctx.players[0]), RED);
    reset_player(&(gctx.players[1]), BLUE);
    reset_projectiles(gctx.blue_projectiles, BLUE);
    reset_projectiles(gctx.red_projectiles, RED);
}



void reset_player(player *p, player_color_type color)
{
    if (color = RED)
    {
        p->position = {.x = WIDTH * 1 / 3, .y = HEIGHT * 1 / 2};
        p->velocity = {.x = -PLAYER_SPEED_STRAIGHT, .y = 0};
    }
    else
    {
        p->position = {.x = WIDTH * 2 / 3, .y = HEIGHT * 1 / 2};
        p->velocity = {.x = PLAYER_SPEED_STRAIGHT, .y = 0};
    }
    p->angle = 0;
    p->lives = PLAYER_MAX_LIVES;
    p->activated_power_up = NONE;
    p->has_power_up = NONE;
    p->power_up_timer = 0;
    p->projectile_cooldown = PROJECTILE_COOLDOWN;
    p->color = color;
}

void reset_projectiles(projectile *p, player_color_type color)
{
    for (int i = 0; i < MAX_PROJECTILES; i++)
    {
        p[i].aggressor = color;
        p[i].is_visible = false;
        p[i].position = {.x = 0., .y = 0};
        p[i].velocity = {.x = 0., .y = 0};
    }
    
}