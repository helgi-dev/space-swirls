#include "main.h"
#include "main_visuals.h"

int main(int argc, char const *argv[])
{
    game_context gctx;
    reset_game_context(&gctx);

    load_all(); 
    
    gctx.state = PLAYING;
    render_and_draw_all();

    // free_sprites(&gctx.sprites);  
    return 0;
}

void reset_game_context(game_context *gctx)
{
    gctx->state   = MAIN_MENU;
    gctx->display = NULL;
    memset(&gctx->sprites, 0, sizeof(sprite_store));

    reset_player(&gctx->players[0], RED);
    reset_player(&gctx->players[1], BLUE);
    reset_projectiles(gctx->blue_projectiles, BLUE);
    reset_projectiles(gctx->red_projectiles,  RED);
    reset_power_ups(gctx->power_ups);

    init_visuals(gctx);

    gctx->display = malloc(sizeof(uint16_t) * WIDTH * HEIGHT);
    if (gctx->display == NULL) {
        fprintf(stderr, "(ERROR) malloc failed for display buffer\n");
        exit(1);
    }
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        gctx->display[i] = BACKGROUND_COLOR;
    }
}

void reset_player(player *p, player_color_type color)
{
    if (color == RED) {
        p->position = (vector2D){.x = WIDTH  * 1 / 3, .y = HEIGHT * 1 / 2};
        p->velocity = (vector2D){.x = -PLAYER_SPEED,  .y = 0};
        p->angle_index          = 28;
    } else {
        p->position = (vector2D){.x = WIDTH  * 2 / 3, .y = HEIGHT * 1 / 2};
        p->velocity = (vector2D){.x =  PLAYER_SPEED,  .y = 0};
        p->angle_index          = 10;
    }
    p->lives                = PLAYER_MAX_LIVES;
    p->activated_power_up   = false;
    p->has_power_up         = false;
    p->active_power_up_type = NONE;
    // maybe add has_power_up type? muze sbirat powerupy kdyz ma powerupy aktivovany?
    p->power_up_timer       = 0;
    p->projectile_cooldown  = PROJECTILE_COOLDOWN;
    p->color                = color;
    p->sprite_size          = PLAYER_SPRITE_SIZE;
    p->sprite_count         = 0;
    p->sprites              = NULL;  // assigned by load_all()
}
    // projectile shot_projectile - what is this for? na co se to ma nastavit pri resetu?

void reset_projectiles(projectile *p, player_color_type color)
{
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        p[i].aggressor    = color;
        p[i].is_visible   = false;
        p[i].position     = (vector2D){.x = 0, .y = 0};
        p[i].velocity     = (vector2D){.x = 0, .y = 0};
        p[i].sprite_size  = PROJECTILE_SPRITE_SIZE;
        p[i].sprite_count = 0;
        p[i].sprites      = NULL;  
    }
}

void reset_power_ups(power_up *p)
{
    for (int i = 0; i < MAX_POWER_UPS; i++) {
        p[i].is_visible   = false;
        p[i].position     = (vector2D){.x = 0, .y = 0};
        p[i].sprite_size  = POWER_UP_SPRITE_SIZE;
        p[i].sprite_count = 0;
        p[i].sprites      = NULL;  
        p[i].type         = NONE;
    }
}
