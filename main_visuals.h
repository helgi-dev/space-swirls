#ifndef MAIN_VISUALS_H
#define MAIN_VISUALS_H

#define TRANSPAREN_COLOR 0xF81F
#define BACKGROUND_COLOR  0xE0




#include "main.h"

//exter to make it "global"
extern unsigned char *mem_base;
extern unsigned char *parlcd_mem_base;

void init_hardware(void);

void render_all(game_context *gctx);
void render_background();
void render_main_menu();
void render_pause_menu();
void render_players(player *p);
void render_projectiles(projectile *p, projectile *pp);
void render_power_ups(power_up *p);
void render_hp(player *p);

#endif