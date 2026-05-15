/**
 * @file menus_handling.h
 * @brief Handling of user input and rendering for various game menus.
 */

#ifndef MENUS_HANDLING_H
#define MENUS_HANDLING_H

#include "main.h"
#include "font_types.h"

// menu input handling

/**
 * @brief Handles hardware knob inputs for the main menu navigation.
 * @param input Pointer to the aggregated hardware input state.
 * @param ctx Pointer to the global game context.
 */
void handle_main_menu_input(hardware_input *input, game_context *ctx);

/**
 * @brief Handles hardware knob inputs for the pause menu navigation.
 * @param input Pointer to the aggregated hardware input state.
 * @param ctx Pointer to the global game context.
 */
void handle_pause_menu_input(hardware_input *input, game_context *ctx);

/**
 * @brief Handles hardware knob inputs for the game over menu navigation.
 * @param input Pointer to the aggregated hardware input state.
 * @param ctx Pointer to the global game context.
 */
void handle_game_over_menu_input(hardware_input *input, game_context *ctx);

// Menu rendering

/**
 * @brief Renders the main menu user interface to the display buffer.
 * @param ctx Pointer to the global game context.
 */
void render_main_menu_ui(game_context *ctx);

/**
 * @brief Renders the pause menu user interface to the display buffer.
 * @param ctx Pointer to the global game context.
 */
void render_pause_menu_ui(game_context *ctx);

/**
 * @brief Renders the game over menu user interface to the display buffer.
 * @param ctx Pointer to the global game context.
 */
void render_game_over_menu_ui(game_context *ctx);

// font rendering logic

/**
 * @brief Calculates the pixel width of a specific character for a given font.
 * @param ch The character to measure.
 * @param fdes Pointer to the font descriptor defining the typography.
 * @return The width of the character in pixels.
 */
int get_char_width(char ch, font_descriptor_t *fdes);

/**
 * @brief Draws a single character on the display buffer.
 * @param x The starting X-coordinate.
 * @param y The starting Y-coordinate.
 * @param ch The character to draw.
 * @param color The RGB565 color to use for the character.
 * @param fdes Pointer to the font descriptor.
 * @param ctx Pointer to the global game context.
 */
void draw_char(int x, int y, char ch, uint16_t color, font_descriptor_t *fdes, game_context *ctx);

/**
 * @brief Draws a null-terminated string on the display buffer.
 * @param x The starting X-coordinate.
 * @param y The starting Y-coordinate.
 * @param str Pointer to the string to be drawn.
 * @param color The RGB565 color to use for the string.
 * @param fdes Pointer to the font descriptor.
 * @param ctx Pointer to the global game context.
 */
void draw_string(int x, int y, const char *str, uint16_t color, font_descriptor_t *fdes, game_context *ctx);

#endif // MENUS_HANDLING_H