#ifndef MAIN_PHYS
#define MAIN_PHYS

#include "main.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define THRUST 0.5
#define FRICTION 0.95

const float cos_table[36] = {
     1.0000f,  0.9848f,  0.9397f,  0.8660f,  0.7660f,  0.6428f,  //   0° -  50°
     0.5000f,  0.3420f,  0.1736f,  0.0000f, -0.1736f, -0.3420f,  //  60° - 110°
    -0.5000f, -0.6428f, -0.7660f, -0.8660f, -0.9397f, -0.9848f,  // 120° - 170°
    -1.0000f, -0.9848f, -0.9397f, -0.8660f, -0.7660f, -0.6428f,  // 180° - 230°
    -0.5000f, -0.3420f, -0.1736f,  0.0000f,  0.1736f,  0.3420f,  // 240° - 290°
     0.5000f,  0.6428f,  0.7660f,  0.8660f,  0.9397f,  0.9848f   // 300° - 350°
};

const float sin_table[36] = {
     0.0000f,  0.1736f,  0.3420f,  0.5000f,  0.6428f,  0.7660f,  //   0° -  50°
     0.8660f,  0.9397f,  0.9848f,  1.0000f,  0.9848f,  0.9397f,  //  60° - 110°
     0.8660f,  0.7660f,  0.6428f,  0.5000f,  0.3420f,  0.1736f,  // 120° - 170°
     0.0000f, -0.1736f, -0.3420f, -0.5000f, -0.6428f, -0.7660f,  // 180° - 230°
    -0.8660f, -0.9397f, -0.9848f, -1.0000f, -0.9848f, -0.9397f,  // 240° - 290°
    -0.8660f, -0.7660f, -0.6428f, -0.5000f, -0.3420f, -0.1736f   // 300° - 350°
};

void update_player_physics(player *p);
void update_shot_projectile_physics(player *p);
void shoot_projectile(player *p);
float calculate_vx(player *p, float speed);
float calculate_vy(player *p, float speed);
void check_angle_index(player *p);
void check_bounds_player(player *p);
int check_bounds_projectile(projectile *p);
bool check_circle_collision(vector2D pos1, float rad1,
     vector2D pos2, float rad2);

#endif