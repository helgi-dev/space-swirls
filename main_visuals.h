#include "main.h"

unsigned char *mem_base;
unsigned char *parlcd_mem_base;

void render_all(game_context *gctx);
void render_background();
void render_main_menu();
void render_pause_menu();
void render_players(player *p);
void render_projectiles(projectile *p, projectile *pp);
void render_power_ups(power_up *p);
void render_hp(player *p);