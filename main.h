#include <stdbool.h>

#define HEIGHT 320
#define WIDTH 480

#define NUM_OF_LEDS 32
#define PLAYER_SPEED_STRAIGHT 5
#define PLAYER_SPEED_ROTATING 5
#define PROJECTILE_SPEED 5

#define WHITE 0xFFFF

typedef enum {
    QUICKER_SHOOTING,
    FASTER_MOVEMENT,
    SCATTER_SHOT,
    ADD_LIVES,
    SHIELD,
} power_up_type;

typedef struct {
    float x;
    float y;
} vector2D;

typedef struct {
    vector2D position;
    vector2D velocity;
    int lives;
    bool activated_power_up;
    bool has_power_up;
    float power_up_timer;
} player;

typedef struct {
    vector2D position;
    int aggressor;
    power_up_type type;
    bool visible;
} projectile;

