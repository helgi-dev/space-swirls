#include <stdlib.h>
#include <time.h>

#include "main.h"
#include "main_visuals.h"
#include "mzapo_parlcd.h"
#include "mzapo_phys.h"
#include "mzapo_regs.h"

// actually defining the global variables here
unsigned char *mem_base;
unsigned char *parlcd_mem_base;

void init_hardware(void)
{
    mem_base = map_phys_address(SPILED_REG_BASE_PHYS, SPILED_REG_SIZE, 0);

    if (mem_base == NULL)
    {
        // (ERROR) Failed to initialize SPILED memory base
        exit(1);
    }

    struct timespec loop_delay = {.tv_sec = 0, .tv_nsec = 20 * 1000 * 1000};
    struct timespec px_delay = {.tv_sec = 0, .tv_nsec = 1 * 1000};

    parlcd_mem_base = map_phys_address(PARLCD_REG_BASE_PHYS, PARLCD_REG_SIZE, 0);
    rgfdsß
    if (parlcd_mem_base == NULL)
    {
        // (ERROR) Failed to initialize PARLCD memory base
        exit(1);
    }
}

void render_all(game_context *gctx)
{
    if (gctx->state == MAIN_MENU)
    {
        render_main_menu();
    }
    else
    {
        render_background();
        render_power_ups(gctx->power_ups);
        render_projectiles(gctx->red_projectiles, gctx->blue_projectiles);
        render_players(gctx->players);
        
        if (gctx->state == PAUSE_MENU)
        {
            render_pause_menu();
        }
    }
}

void render_background()
{
      parlcd_write_cmd(parlcd_mem_base, 0x2c);

    for (int i = 0; i < WIDTH; i++)
    {
        for (int j = 0; j < HEIGHT; j++)
        {
                  parlcd_write_data(parlcd_mem_base, 0b000000011100000);

        }
    }
}

