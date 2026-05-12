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

extern const float cos_table[36];
extern const float sin_table[36];

void update_player_physics(player *p);
void update_power_ups(game_context *gctx);
void update_projectiles_physics(projectile *proj_array);
void shoot_projectile(player *p, projectile *proj_array);
float calculate_vx(player *p, float speed);
float calculate_vy(player *p, float speed);
void check_angle(player *p);
int get_angle_index(int angle);
void check_bounds_player(player *p);
int check_bounds_projectile(projectile *p);
bool check_circle_collision(vector2D pos1, float rad1,
     vector2D pos2, float rad2);
void process_player_input(game_context *gctx);
void fetch_hardware_inputs(game_context *gctx);
void check_all_collisions(game_context *gctx);
void generate_power_ups(power_up *power_up, player *player1, player *player2);

#endif