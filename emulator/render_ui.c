//
// Created by Jirka Bittner on 21.04.2025.
//

#include "render_ui.h"

#include <stdint.h>
#include "math.h"
#include <SDL.h>

#include "emulator_defs.h"
#include "font_types.h"

font_descriptor_t *fdes=&font_winFreeSystem14x16;
int scale = 2;

void draw_pixel(uint32_t *pixels, int x, int y, uint32_t color) {
  pixels[x+WINDOW_WIDTH*y] = color;
}
 
void draw_pixel_big(uint32_t *pixels, int x, int y, uint32_t color) {
  int i,j;
  for (i=0; i<scale; i++) {
    for (j=0; j<scale; j++) {
      draw_pixel(pixels, x+i, y+j, color);
    }
  }
}

int char_width(int ch) {
  int width;
  if (!fdes->width) {
    width = fdes->maxwidth;
  } else {
    width = fdes->width[ch-fdes->firstchar];
  }
  return width;
}
 
void draw_char(uint32_t *pixels, int x, int y, char ch, unsigned short color) {
  int w = char_width(ch);
  const font_bits_t *ptr;
  if ((ch >= fdes->firstchar) && (ch-fdes->firstchar < fdes->size)) {
    if (fdes->offset) {
      ptr = &fdes->bits[fdes->offset[ch-fdes->firstchar]];
    } else {
      int bw = (fdes->maxwidth+15)/16;
      ptr = &fdes->bits[(ch-fdes->firstchar)*bw*fdes->height];
    }
    int i, j;
    for (i=0; i<fdes->height; i++) {
      font_bits_t val = *ptr;
      for (j=0; j<w; j++) {
        if ((val&0x8000)!=0) {
          draw_pixel_big(pixels, x+scale*j, y+scale*i, color);
        } else {
          draw_pixel_big(pixels, x+scale*j, y+scale*i, 0xD3D3D3FF);
        }
        val<<=1;
      }
      ptr++;
    }
  }
}
 
void write_text(uint32_t *pixels, int x, int y, char * str) {
    int i = 0;
    while (*str!=0 && i<3) {
        draw_char(pixels, x, y, *str, 0);
        x+=scale*char_width(*str)+3;
        str++;
        i++;
    }
}

double radians_to_degrees(const double radians){
    return radians * (180.0 / M_PI);
}
double degrees_to_radians(const double degrees){
    return degrees * (M_PI / 180);
}

/**
 * draws a circle in the buffer
 * @param pixels
 * @param width
 * @param center_x
 * @param center_y
 * @param radius
 * @param color
 */
void draw_circle(uint32_t *pixels, int width, int center_x, int center_y, int radius, uint32_t color) {
    int origin_x = center_x - radius;
    int origin_y = center_y - radius;
    int max_x = center_x + radius;
    int max_y = center_y + radius;
    for (int x = origin_x; x < max_x; x++) {
        for (int y = origin_y; y < max_y; y++) {
            const double distance = sqrt((x - center_x) * (x - center_x) + (y - center_y) * (y - center_y));
            if (distance <= radius) {
                pixels[x + y * width] = color;
            }
        }
    }
}

/**
 * return rotated x and y
 * @param x
 * @param y
 * @param rotation
 */
void rotation_matrix(int *x, int *y, const double rotation) {
    const int x_copy = *x, y_copy = *y;
    *x = (int)(x_copy * cos(rotation) - y_copy * sin(rotation));
    *y = (int)(x_copy * sin(rotation) + y_copy * cos(rotation));
}

/**
 * adds a single button to the buffer
 * @param pixels
 * @param rotation
 * @param x
 * @param y
 * @param color
 */
void draw_single_button(uint32_t *pixels, double rotation, int x, int y, uint32_t color, int val) {
    // main button
    char str[10];
    draw_circle(pixels, WINDOW_WIDTH, x, y, BUTTONS_RADIUS, color);
    // rotation indicator
    const int indicator_radius = INDICATOR_CIRCLE_RADIUS;
    int offset_x = 0;
    int offset_y = INDICATOR_CIRCLE_OFFSET_FROM_CENTER;
    rotation_matrix(&offset_x, &offset_y, rotation);

    draw_circle(pixels, WINDOW_WIDTH, x + offset_x, y + offset_y, indicator_radius, 0);
    
    sprintf(str, "%03d", val);
    str[3]=0;
    write_text(pixels, x + INDICATOR_CIRCLE_OFFSET_FROM_CENTER, y - 2*INDICATOR_CIRCLE_OFFSET_FROM_CENTER, str);
}

/**
 * draws 3 buttons in the pixels buffer
 * @param pixels
 * @param rotation
 * @param buttons_position
 */
void draw_buttons(uint32_t *pixels, uint32_t rotation, int **buttons_position, uint32_t red, uint32_t green, uint32_t blue) {
    int distance_between = ((WINDOW_WIDTH - 6 * BUTTONS_RADIUS) - 2 * BUTTONS_POSITION_X) / 2;
    // red
    const double red_rotation = ((((rotation & 0x00FF0000) >> 16) / 255.0) * 2 * M_PI);
    const double green_rotation = ((((rotation & 0x0000FF00) >> 8) / 255.0) * 2 * M_PI);
    const double blue_rotation = (((rotation & 0x000000FF) / 255.0) * 2 * M_PI);
    // red
    buttons_position[0][0] = BUTTONS_POSITION_X + BUTTONS_RADIUS;
    buttons_position[0][1] = BUTTONS_POSITION_Y;
    draw_single_button(pixels, red_rotation, buttons_position[0][0], buttons_position[0][1], red, ((rotation & 0x00FF0000) >> 16));
    // green
    buttons_position[1][0] = BUTTONS_POSITION_X + distance_between + 3 * BUTTONS_RADIUS;
    buttons_position[1][1] = BUTTONS_POSITION_Y;
    draw_single_button(pixels, green_rotation, buttons_position[1][0], buttons_position[1][1], green, ((rotation & 0x0000FF00) >> 8));
    // blue
    buttons_position[2][0] = BUTTONS_POSITION_X + BUTTONS_RADIUS + 2 * (distance_between + 2 * BUTTONS_RADIUS);
    buttons_position[2][1] = BUTTONS_POSITION_Y;
    draw_single_button(pixels, blue_rotation, buttons_position[2][0], buttons_position[2][1], blue, (rotation & 0x000000FF));
}

/**
 * get the angle moved of the button, using law of cosine, update the rotation int
 * @param moved_x
 * @param moved_y
 * @param clicked_x
 * @param clicked_y
 * @param buttons_positions
 * @param button_index
 * @param rotation
 */
void update_rotation(const int moved_x, const int moved_y, const int clicked_x, const int clicked_y, const int *buttons_positions, const int button_index, uint32_t *rotation) {
    static double *buttons_degrees = NULL;
    if (buttons_degrees == NULL) {
        buttons_degrees = (double *)malloc(sizeof(double) * 3);
    }
    if (button_index < 1 || button_index > 3) {
        return;
    }
    // cos = (a^2 + b^2 - c^2)/2ab
    const double c_squared = (clicked_x - moved_x) * (clicked_x - moved_x) + (clicked_y - moved_y) * (clicked_y - moved_y);
    const double a = sqrt((buttons_positions[0] - moved_x) * (buttons_positions[0] - moved_x) + (buttons_positions[1] - moved_y) * (buttons_positions[1] - moved_y));
    const double b = sqrt((buttons_positions[0] - clicked_x) * (buttons_positions[0] - clicked_x) + (buttons_positions[1] - clicked_y) * (buttons_positions[1] - clicked_y));
    // compute the angle we moved
    if (2*a*b == 0) {
        return;
    }
    double cosine_parameter = (a * a + b * b - c_squared) / (2 * a * b);
    if (cosine_parameter > 1) {
        cosine_parameter = 1;
    }
    if (cosine_parameter < -1) {
        cosine_parameter = -1;
    }
    const double radians = acos(cosine_parameter);
    const double delta_degrees = radians_to_degrees(radians);
    // determine if we moved above or below
    const int cross_product = (clicked_x - buttons_positions[0]) * (moved_y - buttons_positions[1]) - (clicked_y - buttons_positions[1]) * (moved_x - buttons_positions[0]);
    if (cross_product > 0) {
        // below
        buttons_degrees[button_index - 1] += delta_degrees;
    }else {
        // above
        buttons_degrees[button_index - 1] -= delta_degrees;
    }
    if (buttons_degrees[button_index - 1] > 360) {
        buttons_degrees[button_index - 1] -= 360;
    }
    if (buttons_degrees[button_index - 1] < 0) {
        buttons_degrees[button_index - 1] += 360;
    }
    // what is the current rotation of this button
    uint32_t current_rotation = ((*rotation) >> (3 - button_index) * 8) & 0xFF;
    // normalize the angle between 0 and 255
    uint32_t angle_255 = (uint32_t)((buttons_degrees[button_index - 1] / 360.0) * 255);
    // add the rotation
    current_rotation = (angle_255) % 255;
    // shift the value back
    current_rotation = current_rotation << (3 - button_index) * 8;
    const uint32_t mask = ~(0xFF << (3 - button_index) * 8);
    (*rotation) &= mask;
    (*rotation) |= current_rotation;
}

void draw_led_line(uint32_t *pixels, volatile unsigned char *spiled_mem_base, int SPILED_REG_LED_LINE_o)
{
    volatile uint32_t *led_line = (volatile uint32_t *)(spiled_mem_base + SPILED_REG_LED_LINE_o);
    uint32_t leds = *led_line;
    uint32_t mask = 0x80000000u;

    int total_width_of_line = NUM_OF_LEDS * LED_WIDTH + (NUM_OF_LEDS - 1) * LED_WIDTH / 2 ;
    int start_x = (WINDOW_WIDTH - total_width_of_line) / 2;
    int start_y = BUTTONS_POSITION_Y + BUTTONS_RADIUS * 2 + LED_WIDTH;

    for (int i = 0; i < NUM_OF_LEDS; i++){
        int led_state = (leds & mask);
        mask >>= 1;
        int led_x = start_x + i*(LED_WIDTH + LED_WIDTH / 2);
        int led_y = start_y;
        //color based on ON or OFF
        uint32_t color = (led_state != 0) ? 0xFFFF00FF : 0x00000000;

        draw_rect(pixels, led_x, led_y, LED_WIDTH, LED_HEIGHT, color);
    }
}


void draw_RGB(uint32_t *pixels, volatile unsigned char *spiled_mem_base, 
                    int SPILED_REG_LED_RGB1_o, int SPILED_REG_LED_RGB2_o){
    volatile uint32_t *rgb1 = (volatile uint32_t *)(spiled_mem_base + SPILED_REG_LED_RGB1_o);
    uint32_t rgb1_val = *rgb1;
    volatile uint32_t *rgb2 = (volatile uint32_t *)(spiled_mem_base + SPILED_REG_LED_RGB2_o);
    uint32_t rgb2_val = *rgb2;

    u_int32_t color1 = (rgb1_val << 8) | 0xFF;
    u_int32_t color2 = (rgb2_val << 8) | 0xFF;

    int start_x_1 = (WINDOW_WIDTH - SCREEN_WIDTH) / 2 + RGB_LED_RADIUS;
    int start_x_2 = WINDOW_WIDTH - start_x_1;
    int start_y = SCREEN_HEIGHT + 3*start_x_1;

    draw_circle(pixels, WINDOW_WIDTH, start_x_1, start_y, RGB_LED_RADIUS, color1);
    draw_circle(pixels, WINDOW_WIDTH, start_x_2, start_y, RGB_LED_RADIUS, color2);
}

void draw_rect(uint32_t *pixels,int led_x,int led_y, int width, int height, uint32_t color){
    for(int x = 0; x < width; x++){
        for(int y = 0; y < height; y++){
            int draw_x = x + led_x;
            int draw_y = y + led_y;
            
            if (draw_x >= 0 && draw_x < WINDOW_WIDTH && draw_y >= 0 && draw_y < WINDOW_HEIGHT) {
                pixels[draw_x + draw_y * WINDOW_WIDTH] = color;
            }
        }
    }

}
