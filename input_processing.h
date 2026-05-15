/**
 * @file input_processing.h
 * @brief Hardware input fetching and game logic input processing.
 */

#ifndef MAIN_INPUT_PROCESSING
#define MAIN_INPUT_PROCESSING

#include "main.h"

/**
 * @brief Processes interpreted inputs and updates player actions (movement, shooting, power-ups).
 * @param gctx Pointer to the global game context.
 */
void process_player_input(game_context *gctx);

/**
 * @brief Fetches raw hardware inputs from knobs and interprets them into clicks, double clicks, and rotation.
 * @param gctx Pointer to the global game context.
 */
void fetch_hardware_inputs(game_context *gctx);

#endif