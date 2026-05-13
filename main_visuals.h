#ifndef MAIN_VISUALS_H
#define MAIN_VISUALS_H

#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdio.h>

#include "main.h"
#include "main_phys.h"
#include "mzapo_parlcd.h"
#include "mzapo_phys.h"
#include "mzapo_regs.h"

#define TRANSPARENT_COLOR 0xF81F
#define BACKGROUND_COLOR  0x20e4

#define RED_COLOR  0xea24
#define BLUE_COLOR  0x455e
#define SHIELD_COLOR 0xc77d



extern unsigned char *mem_base;
extern unsigned char *parlcd_mem_base;
extern game_context  *gctx;

// Init
void init_visuals(game_context *new_gctx);

// Render + draw
void render_and_draw_all();
void render_all();
void draw_all();
void render_game();
void render_pause_menu();
void render_main_menu();
void render_game_over_menu();
void render_background();
void render_sprite(uint16_t *sprite, int px, int py, int size);
void render_projectiles(projectile *projectiles);
void render_power_ups(power_up *power_ups);
void render_player(player *p);
void render_active_powerups(game_context *ctx);

// Sprites
void load_all();
void free_sprites(sprite_store *s);

void assign_projectile_sprites(projectile *p, player_color_type color);
void assign_power_up_sprites(power_up *p);

#endif // MAIN_VISUALS_H