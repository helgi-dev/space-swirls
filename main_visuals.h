#ifndef MAIN_VISUALS_H
#define MAIN_VISUALS_H

#define TRANSPAREN_COLOR 0xF81F
#define BACKGROUND_COLOR  0xE0




#include "main.h"

//exter to make it "global"
extern unsigned char *mem_base;
extern unsigned char *parlcd_mem_base;

void init_hardware();
void render_all();
void assign_game_context(game_context *new_gctx);
void render_main_menu();
void render_pause_menu();
void render_game();
void render_hp();

#endif