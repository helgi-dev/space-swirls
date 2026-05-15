/**
 * @file main_visuals.h
 * @brief Visual rendering engine and sprite management.
 */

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

/**
 * @brief Defined transparent color constant.
 */
#define TRANSPARENT_COLOR 0xF81F

/**
 * @brief Default background fill color.
 */
#define BACKGROUND_COLOR  0x20e4

/**
 * @brief Custom color definition for the RED player.
 */
#define RED_COLOR  0xea24

/**
 * @brief Custom color definition for the BLUE player.
 */
#define BLUE_COLOR  0x455e

/**
 * @brief Custom color definition for the active shield outline.
 */
#define SHIELD_COLOR 0xc77d

extern unsigned char *mem_base;
extern unsigned char *parlcd_mem_base;
extern game_context  *gctx;

// Init
/**
 * @brief Initializes visual display mapping.
 * @param new_gctx Pointer to the global context.
 */
void init_visuals(game_context *new_gctx);

// Render + draw
/** @brief Renders the current frame and writes it to the physical LCD. */
void render_and_draw_all();
/** @brief Logic for rendering based on current game state. */
void render_all();
/** @brief Physical transfer of buffer to LCD memory. */
void draw_all();
/** @brief Rendering logic for active gameplay. */
void render_game();
/** @brief Renders pause menu elements. */
void render_pause_menu();
/** @brief Renders main menu elements. */
void render_main_menu();
/** @brief Renders game over screen elements. */
void render_game_over_menu();
/** @brief Overwrites display buffer with background color. */
void render_background();
/** @brief Draws a specific sprite frame at given coordinates. */
void render_sprite(uint16_t *sprite, int px, int py, int size);
/** @brief Renders active projectiles to the frame buffer. */
void render_projectiles(projectile *projectiles);
/** @brief Renders active power-ups to the frame buffer. */
void render_power_ups(power_up *power_ups);
/** @brief Specialized player rendering including hit effects and shield outlines. */
void render_player(player *p);
/** @brief Displays names of picked-up power-ups in screen corners. */
void render_active_powerups(game_context *ctx);

// Sprites
/** @brief Links embedded static sprite arrays to the game context. */
void load_all();
/** @brief Frees loaded sprite data from memory. */
void free_sprites(sprite_store *s);

/** @brief Assigns correct visual sprite to a projectile. */
void assign_projectile_sprites(projectile *p, player_color_type color);
/** @brief Assigns correct visual sprite sequence to a power-up. */
void assign_power_up_sprites(power_up *p);

#endif // MAIN_VISUALS_H