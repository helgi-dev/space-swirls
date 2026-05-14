#ifndef MENUS_HANDLING_H
#define MENUS_HANDLING_H

#include "main.h"
#include "font_types.h"

// men input handling
void handle_main_menu_input(hardware_input *input, game_context *ctx);
void handle_pause_menu_input(hardware_input *input, game_context *ctx);
void handle_game_over_menu_input(hardware_input *input, game_context *ctx);

// Menu rendering
void render_main_menu_ui(game_context *ctx);
void render_pause_menu_ui(game_context *ctx);
void render_game_over_menu_ui(game_context *ctx);

// font rendering logic
int get_char_width(char ch, font_descriptor_t *fdes);
void draw_char(int x, int y, char ch, uint16_t color, font_descriptor_t *fdes, game_context *ctx);
void draw_string(int x, int y, const char *str, uint16_t color, font_descriptor_t *fdes, game_context *ctx);

#endif // MENUS_HANDLING_H