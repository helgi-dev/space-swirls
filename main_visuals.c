/**
 * @file main_visuals.c
 * @brief Implementation of sprite rendering and color manipulation effects.
 */

#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdio.h>
#include <stdint.h>

#include "main.h"
#include "main_visuals.h"
#include "mzapo_parlcd.h"
#include "mzapo_phys.h"
#include "mzapo_regs.h"
#include "menus_handling.h"
#include "bounds_check.h"

#include "red_player.h"
#include "blue_player.h"
#include "red_projectiles.h"
#include "blue_projectiles.h"
#include "power_ups.h"

const char* power_up_names[] = {
    "",               
    "QUICK SHOOT",    
    "SPEED UP",       
    "SCATTER",        
    "EXTRA LIFE",     
    "SHIELD"          
};

unsigned char *mem_base;
unsigned char *parlcd_mem_base;
game_context *gctx;

/**
 * @brief Initializes peripheral memory mapping for SPILED and PARLCD.
 */
void init_visuals(game_context *new_gctx)
{
    mem_base = map_phys_address(SPILED_REG_BASE_PHYS, SPILED_REG_SIZE, 0);
    if (mem_base == NULL)
    {
        fprintf(stderr, "(ERROR) Failed to initialize SPILED memory base\n");
        exit(1);
    }

    parlcd_mem_base = map_phys_address(PARLCD_REG_BASE_PHYS, PARLCD_REG_SIZE, 0);
    if (parlcd_mem_base == NULL)
    {
        fprintf(stderr, "(ERROR) Failed to initialize PARLCD memory base\n");
        exit(1);
    }

    gctx = new_gctx;
}

/**
 * @brief Loads embedded sprite arrays into the sprite store and assigns them.
 */
void load_all()
{
    sprite_store *s = &gctx->sprites;

    s->red_player = (uint16_t*)red_player_array;
    s->red_player_count = red_player_frame_count;

    s->blue_player = (uint16_t*)blue_player_array;
    s->blue_player_count = blue_player_frame_count;

    s->red_proj = (uint16_t*)red_projectiles_array;
    s->red_proj_count = red_projectiles_frame_count;

    s->blue_proj = (uint16_t*)blue_projectiles_array;
    s->blue_proj_count = blue_projectiles_frame_count;

    s->power_up = (uint16_t*)power_ups_array;
    s->power_up_count = power_ups_frame_count;

    fprintf(stderr, "(DEBUG) Embedded sprites loaded successfully\n");

    gctx->players[RED].sprites = s->red_player;
    gctx->players[RED].sprite_count = s->red_player_count;

    gctx->players[BLUE].sprites = s->blue_player;
    gctx->players[BLUE].sprite_count = s->blue_player_count;

    gctx->players[RED].shot_projectile.sprites = s->red_proj;
    gctx->players[RED].shot_projectile.sprite_count = s->red_proj_count;
    
    gctx->players[BLUE].shot_projectile.sprites = s->blue_proj;
    gctx->players[BLUE].shot_projectile.sprite_count = s->blue_proj_count;

    for (int i = 0; i < MAX_PROJECTILES; i++)
    {
        gctx->red_projectiles[i].sprites = s->red_proj;
        gctx->red_projectiles[i].sprite_count = s->red_proj_count;
        gctx->blue_projectiles[i].sprites = s->blue_proj;
        gctx->blue_projectiles[i].sprite_count = s->blue_proj_count;
    }

    for (int i = 0; i < MAX_POWER_UPS; i++)
    {
        gctx->power_ups[i].sprites = s->power_up;
        gctx->power_ups[i].sprite_count = s->power_up_count;
    }
}

/**
 * @brief Assigns the base power-up sprites from the store to a power-up entity.
 */
void assign_power_up_sprites(power_up *p)
{
    p->sprites = gctx->sprites.power_up;
    p->sprite_count = gctx->sprites.power_up_count;
}

/**
 * @brief Zeroes out the sprite storage, clearing pointers.
 */
void free_sprites(sprite_store *s)
{
    memset(s, 0, sizeof(sprite_store));
}

/**
 * @brief Helper that groups together the logic rendering and the physical screen draw.
 */
void render_and_draw_all()
{
    render_all();
    draw_all();
}

/**
 * @brief Selects the correct rendering routine based on the current game state.
 */
void render_all()
{
    if (gctx->state == MAIN_MENU)
        render_main_menu();
    else if (gctx->state == PAUSE_MENU)
        render_pause_menu();
    else if (gctx->state == PLAYING)
        render_game();
        else if (gctx->state == GAME_OVER)
        render_game_over_menu();
}

/**
 * @brief Flushes the internal display buffer to the physical PARLCD memory.
 */
void draw_all()
{
    parlcd_write_cmd(parlcd_mem_base, 0x2c);
    for (int i = 0; i < WIDTH * HEIGHT; i++)
    {
        parlcd_write_data(parlcd_mem_base, gctx->display[i]);
    }
}

/**
 * @brief Renders the active gameplay elements: background, entities, and UI text.
 */
void render_game()
{
    render_background();
    render_power_ups(gctx->power_ups);
    render_projectiles(gctx->red_projectiles);
    render_projectiles(gctx->blue_projectiles);
    render_player(&gctx->players[0]);
    render_player(&gctx->players[1]);
    render_active_powerups(gctx);
}

/**
 * @brief Renders the main menu background and user interface elements.
 */
void render_main_menu()
{
    render_background();
    render_main_menu_ui(gctx);
}

/**
 * @brief Renders the pause menu background and user interface elements.
 */
void render_pause_menu()
{
    render_background();
    render_pause_menu_ui(gctx);
}

/**
 * @brief Renders the game over screen background and user interface elements.
 */
void render_game_over_menu() {
    render_background();
    render_game_over_menu_ui(gctx);
}

/**
 * @brief Fills the entire display buffer with the defined BACKGROUND_COLOR.
 */
void render_background()
{
    for (int i = 0; i < WIDTH * HEIGHT; i++)
    {
        gctx->display[i] = BACKGROUND_COLOR;
    }
}

/**
 * @brief Core function to blit a raw 2D sprite array onto the display buffer.
 */
void render_sprite(uint16_t *sprite, int px, int py, int size)
{
    for (int row = 0; row < size; row++)
    {
        for (int col = 0; col < size; col++)
        {
            uint16_t color = sprite[row * size + col];
            if (color == TRANSPARENT_COLOR)
                continue;

            int x = px + col;
            int y = py + row;
            if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
                continue;

            gctx->display[y * WIDTH + x] = color;
        }
    }
}

/**
 * @brief Helper function to apply hit damage tint.
 * @param color The original pixel in RGB565.
 * @return uint16_t The tinted pixel.
 */
uint16_t apply_hit_tint(uint16_t color) {
    uint16_t r = (color & RGB565_RED_MASK) >> 11;
    uint16_t g = (color & RGB565_GREEN_MASK) >> 5;
    uint16_t b = (color & RGB565_BLUE_MASK);

    r = (r + RED_TINT_ADD > 31) ? 31 : r + RED_TINT_ADD;
    g = (g > GREEN_TINT_SUB) ? g - GREEN_TINT_SUB : 0;
    b = (b > BLUE_TINT_SUB) ? b - BLUE_TINT_SUB : 0;

    return (r << 11) | (g << 5) | b;
}

/**
 * @brief Renders the player sprite, applying transformations like rotation, shield outlines, and damage tint.
 */
void render_player(player *p)
{
    if (p->sprites == NULL || p->sprite_count == 0)
        return;
    check_angle(p);
    int idx = p->angle / (FULL_CIRCLE / p->sprite_count);
    uint16_t *frame = p->sprites + idx * p->sprite_size * p->sprite_size;

    bool has_shield = (p->activated_power_up && p->active_power_up_type == SHIELD);

    for (int row = 0; row < p->sprite_size; row++) {
        for (int col = 0; col < p->sprite_size; col++) {
            uint16_t color = frame[row * p->sprite_size + col];
            
            if (color == TRANSPARENT_COLOR) {
                if (has_shield) {
                    bool is_outline = false;
                    if (row > 0 && frame[(row - 1) * p->sprite_size + col] != TRANSPARENT_COLOR) is_outline = true;
                    else if (row < p->sprite_size - 1 && frame[(row + 1) * p->sprite_size + col] != TRANSPARENT_COLOR) is_outline = true;
                    else if (col > 0 && frame[row * p->sprite_size + col - 1] != TRANSPARENT_COLOR) is_outline = true;
                    else if (col < p->sprite_size - 1 && frame[row * p->sprite_size + col + 1] != TRANSPARENT_COLOR) is_outline = true;

                    if (is_outline) {
                        int x = (int)p->position.x + col;
                        int y = (int)p->position.y + row;
                        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
                            gctx->display[y * WIDTH + x] = SHIELD_COLOR;
                        }
                    }
                }
                continue;
            }

            if (p->hit_timer > 0.0f) {
                color = apply_hit_tint(color);
            }

            int x = (int)p->position.x + col;
            int y = (int)p->position.y + row;
            if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
                gctx->display[y * WIDTH + x] = color;
            }
        }
    }
}

/**
 * @brief Iterates over the projectile array and renders those that are currently visible.
 */
void render_projectiles(projectile *projectiles)
{
    for (int i = 0; i < MAX_PROJECTILES; i++)
    {
        projectile *p = &projectiles[i];
        if (!p->is_visible || p->sprites == NULL || p->sprite_count == 0)
            continue;
        render_sprite(p->sprites, (int)p->position.x, (int)p->position.y, p->sprite_size);
    }
}

/**
 * @brief Renders visible power-up drops in the playing area.
 */
void render_power_ups(power_up *power_ups)
{
    for (int i = 0; i < MAX_POWER_UPS; i++)
    {
        power_up *p = &power_ups[i];
        if (!p->is_visible || p->sprites == NULL || p->sprite_count == 0)
            continue;
        
        uint16_t *frame = p->sprites + (p->current_frame * p->sprite_size * p->sprite_size);
        render_sprite(frame, (int)p->position.x, (int)p->position.y, p->sprite_size);
    }
}

/**
 * @brief Draws the text identifiers of currently held/active power-ups for both players.
 */
void render_active_powerups(game_context *ctx) 
{
    font_descriptor_t *font = &font_winFreeSystem14x16;
    
    player *p_red = &ctx->players[RED];
    if (p_red->has_power_up) {
        const char* name = power_up_names[p_red->active_power_up_type];
        uint16_t color = p_red->activated_power_up ? 0xFFFF : RED_COLOR; 
        draw_string(15, 10, name, color, font, ctx);
    }

    player *p_blue = &ctx->players[BLUE];
    if (p_blue->has_power_up) {
        const char* name = power_up_names[p_blue->active_power_up_type];
        uint16_t color = p_blue->activated_power_up ? 0xFFFF : BLUE_COLOR;
        
        draw_string(WIDTH - 100, 10, name, color, font, ctx);
    }
}