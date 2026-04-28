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

unsigned char *mem_base;
unsigned char *parlcd_mem_base;
game_context *gctx;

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

void load_all()
{
    sprite_store *s = &gctx->sprites;

    s->red_player_count = load_sprites("resources/sprites/red_player",
                                       PLAYER_SPRITE_SIZE, &s->red_player);
    s->blue_player_count = load_sprites("resources/sprites/blue_player",
                                        PLAYER_SPRITE_SIZE, &s->blue_player);
    s->red_proj_count = load_sprites("resources/sprites/red_projectiles",
                                     PROJECTILE_SPRITE_SIZE, &s->red_proj);
    s->blue_proj_count = load_sprites("resources/sprites/blue_projectiles",
                                      PROJECTILE_SPRITE_SIZE, &s->blue_proj);
    s->power_up_count = load_sprites("resources/sprites/power_ups",
                                     POWER_UP_SPRITE_SIZE, &s->power_up);
    gctx->players[0].sprites = s->red_player;
    gctx->players[0].sprite_count = s->red_player_count;

    gctx->players[1].sprites = s->blue_player;
    gctx->players[1].sprite_count = s->blue_player_count;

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

void assign_power_up_sprites(power_up *p)
{
    p->sprites = gctx->sprites.power_up;
    p->sprite_count = gctx->sprites.power_up_count;
}

void free_sprites(sprite_store *s)
{
    free(s->red_player);
    free(s->blue_player);
    free(s->red_proj);
    free(s->blue_proj);
    free(s->power_up);
    memset(s, 0, sizeof(sprite_store));
}

void render_and_draw_all()
{
    render_all();
    draw_all();
}

void render_all()
{
    if (gctx->state == MAIN_MENU)
        render_main_menu();
    else if (gctx->state == PAUSE_MENU)
        render_pause_menu();
    else if (gctx->state == PLAYING)
        render_game();
}

void draw_all()
{
    parlcd_write_cmd(parlcd_mem_base, 0x2c);
    for (int i = 0; i < WIDTH * HEIGHT; i++)
    {
        parlcd_write_data(parlcd_mem_base, gctx->display[i]);
    }
}

void render_game()
{
    render_background();
    render_power_ups(gctx->power_ups);
    render_projectiles(gctx->red_projectiles);
    render_projectiles(gctx->blue_projectiles);
    render_player(&gctx->players[0]);
    render_player(&gctx->players[1]);
}

void render_pause_menu() { /* TODO */ }
void render_main_menu() { /* TODO */ }

void render_background()
{
    for (int i = 0; i < WIDTH * HEIGHT; i++)
    {
        gctx->display[i] = BACKGROUND_COLOR;
    }
}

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

void render_player(player *p)
{
    if (p->sprites == NULL || p->sprite_count == 0)
        return;
    int idx = p->angle_index % p->sprite_count;
    uint16_t *frame = p->sprites + idx * p->sprite_size * p->sprite_size;
    render_sprite(frame, (int)p->position.x, (int)p->position.y, p->sprite_size);
}

void render_projectiles(projectile *projectiles)
{
    for (int i = 0; i < MAX_PROJECTILES; i++)
    {
        projectile *p = &projectiles[i];
        if (!p->is_visible || p->sprites == NULL || p->sprite_count == 0)
            continue;
        // single-frame projectile; extend with angle_index if you add rotation
        render_sprite(p->sprites, (int)p->position.x, (int)p->position.y, p->sprite_size);
    }
}

void render_power_ups(power_up *power_ups)
{
    for (int i = 0; i < MAX_POWER_UPS; i++)
    {
        power_up *p = &power_ups[i];
        if (!p->is_visible || p->sprites == NULL || p->sprite_count == 0)
            continue;
        render_sprite(p->sprites, (int)p->position.x, (int)p->position.y, p->sprite_size);
    }
}

int load_sprites(const char *path, int size, uint16_t **out_sprites)
{
    char file_path[256];
    int count = 0;

    while (1)
    {
        snprintf(file_path, sizeof(file_path), "%s/%03d.bin", path, count);
        FILE *f = fopen(file_path, "rb");
        if (f == NULL)
            break;
        fclose(f);
        count++;
    }

    if (count == 0)
    {
        fprintf(stderr, "(ERROR) No .bin sprite files found in: %s\n", path);
        *out_sprites = NULL;
        return 0;
    }

    uint16_t *sprites = malloc((size_t)count * size * size * sizeof(uint16_t));
    if (sprites == NULL)
    {
        fprintf(stderr, "(ERROR) malloc failed for sprites in: %s\n", path);
        *out_sprites = NULL;
        return 0;
    }

    for (int i = 0; i < count; i++)
    {
        snprintf(file_path, sizeof(file_path), "%s/%03d.bin", path, i);
        uint16_t *frame = sprites + i * size * size;
        if (!load_sprite_from_file(file_path, size, frame))
        {
            free(sprites);
            *out_sprites = NULL;
            return 0;
        }
    }

    fprintf(stderr, "(DEBUG) Loaded %d frame(s) (%dx%d) from: %s\n",
            count, size, size, path);
    *out_sprites = sprites;
    return count;
}

int load_sprite_from_file(const char *path, int size, uint16_t *sprite)
{
    FILE *file = fopen(path, "rb");
    if (file == NULL)
    {
        fprintf(stderr, "(ERROR) Could not open: %s\n", path);
        return 0;
    }

    size_t expected = (size_t)(size * size);
    size_t got = fread(sprite, sizeof(uint16_t), expected, file);
    fclose(file);

    if (got != expected)
    {
        fprintf(stderr, "(ERROR) Short read in %s: expected %zu pixels, got %zu\n",
                path, expected, got);
        return 0;
    }

    return 1;
}
