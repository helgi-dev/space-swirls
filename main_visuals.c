#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#include "main.h"
#include "main_visuals.h"
#include "mzapo_parlcd.h"
#include "mzapo_phys.h"
#include "mzapo_regs.h"

// actually defining the global variables here
unsigned char *mem_base;
unsigned char *parlcd_mem_base;
game_context *gctx;

void init_hardware()
{

    mem_base = map_phys_address(SPILED_REG_BASE_PHYS, SPILED_REG_SIZE, 0);

    if (mem_base == NULL)
    {
        fprintf(stderr, "(ERROR) Failed to initialize SPILED memory base\n");
        exit(1);
    }

    struct timespec loop_delay = {.tv_sec = 0, .tv_nsec = 20 * 1000 * 1000};
    struct timespec px_delay = {.tv_sec = 0, .tv_nsec = 1 * 1000};

    parlcd_mem_base = map_phys_address(PARLCD_REG_BASE_PHYS, PARLCD_REG_SIZE, 0);

    if (parlcd_mem_base == NULL)
    {
        fprintf(stderr, "(ERROR) Failed to initialize PARLCD memory base\n");
        exit(1);
    }
}

void assign_game_context(game_context *new_gctx)
{
    gctx = new_gctx;
}

void render_all()
{
    if (gctx->state == MAIN_MENU)
    {
        render_main_menu();
    }
    else if (gctx->state == PAUSE_MENU)
    {
        render_pause_menu();
    }
    else if (gctx->state == PLAYING)
    {
        render_game();
    }
    else if (gctx->state == GAME_OVER)
    {

    }
    else
    {

    }
}

void render_game()
{
    parlcd_write_cmd(parlcd_mem_base, 0x2c);

    for (int i = 0; i < WIDTH; i++)
    {
        for (int j = 0; j < HEIGHT; j++)
        {
            parlcd_write_data(parlcd_mem_base, BACKGROUND_COLOR);
        }
    }
}

void render_pause_menu()
{}


void render_main_menu()
{}