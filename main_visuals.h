#ifndef MAIN_VISUALS_H
#define MAIN_VISUALS_H

#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#include "main.h"
#include "main_visuals.h"
#include "mzapo_parlcd.h"
#include "mzapo_phys.h"
#include "mzapo_regs.h"

#define TRANSPAREN_COLOR 0xF81F
#define BACKGROUND_COLOR  0xE0




#include "main.h"

//extern to make it "global"
extern unsigned char *mem_base;
extern unsigned char *parlcd_mem_base;
extern game_context *gctx;

void init_hardware();
void render_all();
void assign_game_context(game_context *new_gctx);
void render_main_menu();
void render_pause_menu();
void render_game();
void render_hp();

#endif