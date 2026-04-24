//
// Created by Jirka Bittner on 21.04.2025.
//

#ifndef SDL_UTILITY_H
#define SDL_UTILITY_H
#ifdef __APPLE__
#include <SDL_render.h>
#endif
#ifdef __linux__
#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>
#endif

#endif //SDL_UTILITY_H
void sdl_init(unsigned char* lcd_mem,unsigned char* volatile spiled_mem_base);
SDL_Texture* sdl_create_16bit_texture(SDL_Renderer* renderer);
void sdl_update_16bit_texture(SDL_Texture* texture,const uint16_t* pixels);
void sdl_render_frame(SDL_Renderer* renderer, const uint16_t* screen_pixels,const uint32_t* hardware_pixels);
SDL_Texture* sdl_create_32bit_texture(SDL_Renderer* renderer);
void sdl_update_32bit_texture(SDL_Texture* texture,const uint32_t* pixels);
int get_pressed_button(const int coordinate_x,const int coordinate_y,int** buttons_positions,const int radius,uint32_t rotation);
void copy_lcd_pixels(uint16_t* pixels, uint16_t* copy_pixels);