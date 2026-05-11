/*
HOW TO USE
if (gctx.state == MAIN_MENU) {
    handle_main_menu_input(&current_hw_input, &gctx);
} else if (gctx.state == PAUSE_MENU) {
    handle_pause_menu_input(&current_hw_input, &gctx);
}

*/

#include "menus_handling.h"
#include "main_visuals.h" // (CHANGE) needed for WIDTH, HEIGHT

static int main_menu_selection = 0;  // 0 = Play, 1 = Quit
static int pause_menu_selection = 0; // 0 = Resume, 1 = Main Menu

int get_char_width(char ch, font_descriptor_t *fdes) 
{
    if (ch < fdes->firstchar || ch >= fdes->firstchar + fdes->size) {
        ch = fdes->defaultchar;
    }
    int ch_idx = ch - fdes->firstchar;
    if (fdes->width) {
        return fdes->width[ch_idx];
    }
    return fdes->maxwidth;
}

void draw_char(int x, int y, char ch, uint16_t color, font_descriptor_t *fdes, game_context *ctx) 
{
    if (ch < fdes->firstchar || ch >= fdes->firstchar + fdes->size) {
        ch = fdes->defaultchar;
    }
    int ch_idx = ch - fdes->firstchar;
    int w = fdes->width ? fdes->width[ch_idx] : fdes->maxwidth;
    int offset = fdes->offset ? fdes->offset[ch_idx] : ch_idx * fdes->height;

    for (int i = 0; i < fdes->height; i++) {
        uint16_t row = fdes->bits[offset + i];
        for (int j = 0; j < w; j++) {
            if ((row >> (15 - j)) & 1) {
                int px = x + j;
                int py = y + i;
                if (px >= 0 && px < WIDTH && py >= 0 && py < HEIGHT) {
                    ctx->display[py * WIDTH + px] = color;
                }
            }
        }
    }
}

void draw_string(int x, int y, const char *str, uint16_t color, font_descriptor_t *fdes, game_context *ctx) 
{
    int current_x = x;
    while (*str) {
        draw_char(current_x, y, *str, color, fdes, ctx);
        current_x += get_char_width(*str, fdes);
        str++;
    }
}

void handle_main_menu_input(hardware_input *input, game_context *ctx) 
{
    if (input->red_knob.delta_rotation > 0) {
        main_menu_selection = (main_menu_selection + 1) % 2;
    } else if (input->red_knob.delta_rotation < 0) {
        main_menu_selection = (main_menu_selection - 1 + 2) % 2;
    }

    if (input->red_knob.one_click) {
        if (main_menu_selection == 0) {
            ctx->state = PLAYING;
        } else {
            printf("(DEBUG) Quit selected in main menu\\n");
            exit(0);
        }
    }
}

void handle_pause_menu_input(hardware_input *input, game_context *ctx) 
{
    if (input->red_knob.delta_rotation > 0) {
        pause_menu_selection = (pause_menu_selection + 1) % 2;
    } else if (input->red_knob.delta_rotation < 0) {
        pause_menu_selection = (pause_menu_selection - 1 + 2) % 2;
    }

    if (input->red_knob.one_click) {
        if (pause_menu_selection == 0) {
            ctx->state = PLAYING;
        } else {
            ctx->state = MAIN_MENU;
        }
    }
}

void render_main_menu_ui(game_context *ctx) 
{
    font_descriptor_t *font = &font_winFreeSystem14x16;
    
    draw_string(200, 100, "MAIN MENU", WHITE, font, ctx);
    
    uint16_t play_color = (main_menu_selection == 0) ? 0x07E0 : WHITE; 
    uint16_t quit_color = (main_menu_selection == 1) ? 0xF800 : WHITE; 

    draw_string(210, 150, "Play", play_color, font, ctx);
    draw_string(210, 180, "Quit", quit_color, font, ctx);
}

void render_pause_menu_ui(game_context *ctx) 
{
    font_descriptor_t *font = &font_winFreeSystem14x16;
    
    draw_string(200, 100, "PAUSED", WHITE, font, ctx);
    
    uint16_t resume_color = (pause_menu_selection == 0) ? 0x07E0 : WHITE; 
    uint16_t menu_color   = (pause_menu_selection == 1) ? 0x07FF : WHITE; 

    draw_string(210, 150, "Resume", resume_color, font, ctx);
    draw_string(190, 180, "Main Menu", menu_color, font, ctx);
}