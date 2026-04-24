/*

int main(void) {
    // Initialize hardware (LCD, LED, Knobs, Serial)
    init_hardware();

    game_context context = {
        .state = MAIN_MENU,
        // (CHANGE) no... initialize players and structures to default state
    };

    while (context.state != GAME_OVER) {
        float dt = get_delta_time();

        // 1. Process inputs and update game state
        game_update(&context, dt);

        // 2. Render to hardware (LCD + LEDs)
        game_render(&context);
    }

    return 0;
}

*/

#include "main.h"
#include "main_visuals.h"

int main(int argc, char const *argv[])
{
    game_context gctx = {.state = MAIN_MENU};
    reset_player(&(gctx.players[0]), RED);
    reset_player(&(gctx.players[1]), BLUE);
    reset_projectiles(gctx.blue_projectiles, BLUE);
    reset_projectiles(gctx.red_projectiles, RED);
    init_hardware();
    assign_game_context(&(gctx));


    gctx.state = PLAYING;
    render_all();
    
}

void reset_player(player *p, player_color_type color)
{
    if (color == RED)
    {
        p->position = (vector2D){.x = WIDTH * 1 / 3, .y = HEIGHT * 1 / 2};
        p->velocity = (vector2D){.x = -PLAYER_SPEED, .y = 0};
    }
    else
    {
        p->position = (vector2D){.x = WIDTH * 2 / 3, .y = HEIGHT * 1 / 2};
        p->velocity = (vector2D){.x = PLAYER_SPEED, .y = 0};
    }
    p->angle_index = 0;
    p->lives = PLAYER_MAX_LIVES;
    p->activated_power_up = NONE;
    p->has_power_up = NONE;
    p->power_up_timer = 0;
    p->projectile_cooldown = PROJECTILE_COOLDOWN;
    p->color = color;
    p->sprite_size = PLAYER_SPRITE_SIZE;
}

void reset_projectiles(projectile *p, player_color_type color)
{
    for (int i = 0; i < MAX_PROJECTILES; i++)
    {
        p[i].aggressor = color;
        p[i].is_visible = false;
        p[i].position = (vector2D){.x = 0., .y = 0};
        p[i].velocity = (vector2D){.x = 0., .y = 0};
        p[i].sprite_size = PROJECTILE_SPRITE_SIZE;
    }
}