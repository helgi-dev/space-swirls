//
// Created by Jirka Bittner on 21.04.2025.
//
#include <stdint.h>
#ifndef RENDER_UI_H
#define RENDER_UI_H
#define INDICATOR_CIRCLE_OFFSET_FROM_CENTER -30
#define INDICATOR_CIRCLE_RADIUS 18

void rotation_matrix(int *x, int *y, const double rotation);
void draw_circle(uint32_t* pixels,int width,int origin_x, int origin_y, int radius,uint32_t color);
void draw_buttons(uint32_t* pixels, uint32_t rotation,int** buttons_position, uint32_t red, uint32_t green,uint32_t blue);
void update_rotation(const int moved_x,const int moved_y,const int clicked_x,const int clicked_y,const int* buttons_positions, const int button_index,uint32_t* rotation);
void draw_led_line(uint32_t *pixels, volatile unsigned char *spiled_mem_base, int SPILED_REG_LED_LINE_o);
void draw_RGB(uint32_t *pixels, volatile unsigned char *spiled_mem_base, int SPILED_REG_LED_RGB1_o, int SPILED_REG_LED_RGB2_o);
void draw_rect(uint32_t *pixels,int led_x,int led_y, int width, int height, uint32_t color);
#endif //RENDER_UI_H