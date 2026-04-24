//
// Created by Jirka Bittner on 21.04.2025.
//

#include "sdl_utility.h"
#include <SDL.h>
#include "render_ui.h"
#include <pthread.h>
#include <stdio.h>
#include <sys/errno.h>

#include "emul_lcd.h"
#include "mzapo_regs.h"
#include "emulator_defs.h"

int main(int argc, char *argv[]) {
    unsigned char* parlcd_mem_base = create_shared_mem_emul(PARLCD_REG_BASE_PHYS);
    unsigned char* volatile spiled_mem_base = create_shared_mem_emul(SPILED_REG_BASE_PHYS);
    //unlock the lock, allow users to connect to the system

    //initialize the window
    sdl_init(parlcd_mem_base, spiled_mem_base);
}

void copy_rotation(volatile unsigned char* memory_base, const uint32_t rotation);
void save_knob(uint32_t *pixels, uint32_t *rotation, int** buttons_position, volatile unsigned char* memory_base, int knob);
void delete_knob(uint32_t rotation, volatile unsigned char* memory_base);
void change_color_knob(uint32_t *pixels, uint32_t rotation, int** buttons_position, int knob);

void sdl_init(unsigned char* lcd_mem,unsigned char* volatile spiled_mem_base) {
    if (SDL_Init(SDL_INIT_EVERYTHING) < 0) {
        fprintf(stderr, "ERROR cannot initialize sdl: %s\n", SDL_GetError());
    }

    SDL_Window *window = SDL_CreateWindow("APO EMULATOR",
                                         SDL_WINDOWPOS_CENTERED,
                                         SDL_WINDOWPOS_CENTERED,
                                         WINDOW_WIDTH, WINDOW_HEIGHT,
                                         SDL_WINDOW_SHOWN);
    if (!window) {
        fprintf(stderr,"ERROR Failed to create window: %s\n", SDL_GetError());
        SDL_Quit();
        exit(-1);
    }

    // Create a renderer
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        fprintf(stderr,"ERROR Failed to create renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        exit(-1);
    }

    // Main loop flag
    int running = 1;
    SDL_Event event;

    uint16_t* screen_pixels = (uint16_t*)calloc(SCREEN_WIDTH * SCREEN_HEIGHT, sizeof(uint16_t));
    uint32_t* hardware_pixels = (uint32_t*)calloc(WINDOW_WIDTH * WINDOW_HEIGHT, sizeof(uint32_t));
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++) {
        screen_pixels[i] = 0;
    }
    for (int i = 0; i < WINDOW_WIDTH * WINDOW_HEIGHT; i++) {
        hardware_pixels[i] = 0xD3D3D3FF; //grey background
    }
    //initialize values
    int** buttons_positions = malloc(3*sizeof(int*));
    if (buttons_positions == NULL) {
        fprintf(stderr, "ERROR Failed to allocate memory for buttons_positions\n");
        exit(-1);
    }
    for (int i = 0; i < 3; i++) {
        buttons_positions[i] = malloc(2*sizeof(int));
        if (buttons_positions[i] == NULL) {
            fprintf(stderr, "ERROR Failed to allocate memory for buttons_positions[%d]\n",i);
            exit(-1);
        }
    }
    int clicked_button = 0;

    //map the memory for the knobs
    uint32_t rotation = 0;
    int mouse_x = 0;
    int mouse_y = 0;
    int clicked_x = 0;
    int clicked_y = 0;
    uint8_t mouse_button_state = 0;
    uint32_t click_time = 0;
    int darken_button = 10; // 10 = no dark button, value which is not used
    int clicked = 0; // for unpressing button

    while (running) {
        // get current time in ms
        uint32_t now = SDL_GetTicks(); 

        // Event handling
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    running = 0;
                    break;
                case SDL_MOUSEMOTION:
                    //moving mouse
                    mouse_x = event.motion.x;
                    mouse_y = event.motion.y;
                    break;
                case SDL_MOUSEBUTTONDOWN:
                    //mouse pressed
                    if (event.button.button == SDL_BUTTON_LEFT) {
                        mouse_button_state = PRESSED;
                        clicked_x = event.button.x;
                        clicked_y = event.button.y;
                    }
                    break;
                case SDL_MOUSEBUTTONUP:
                    //mouse released
                    mouse_button_state = event.button.button;
                    if (event.button.button == SDL_BUTTON_LEFT) {
                        mouse_button_state = RELEASED;
                        clicked_button = 0;
                    }
                    break;
                default:
                    break;
            }
        }
        
        //copy the pixels from the memory to the lcd screen memory
        copy_lcd_pixels((uint16_t*)&(lcd_mem[PARLCD_REG_DATA_o]), screen_pixels);
        // Present what we rendered
        draw_led_line(hardware_pixels, spiled_mem_base, SPILED_REG_LED_LINE_o);
        draw_RGB(hardware_pixels, spiled_mem_base, SPILED_REG_LED_RGB1_o, SPILED_REG_LED_RGB2_o);
        // draw buttons, if pressed in difrrent color
        if (darken_button != 10 && (now - click_time) < BUTTON_DELAY) {
            change_color_knob(hardware_pixels, rotation, buttons_positions, darken_button);         
        }else if(darken_button != 10 && clicked){
            // delete pressed button from memory
            rotation &= ~(0x04000000 | 0x02000000 | 0x01000000);
            delete_knob(rotation,spiled_mem_base);
            clicked = 0;
            // Normal buttons
            draw_buttons(hardware_pixels, rotation, buttons_positions, 0xFF0000FF, 0xFF00FF, 0xFFFF);
            darken_button = 10; // reset
        } else {
            // Normal buttons
            draw_buttons(hardware_pixels, rotation, buttons_positions, 0xFF0000FF, 0xFF00FF, 0xFFFF);
        }
        sdl_render_frame(renderer, screen_pixels,hardware_pixels);

        if (mouse_button_state == PRESSED) {
            //we are pressing buttons
            if (clicked_button == 0) {
                //only assign the value if no button is currently clicked, bcs user can click button and drag mouse over another
                clicked_button = get_pressed_button(mouse_x,mouse_y,buttons_positions,50,rotation);
                printf("Clicked on button %d\n",clicked_button);
            }
            if (clicked_button > 0) {
                update_rotation(mouse_x,mouse_y,clicked_x,clicked_y,buttons_positions[clicked_button-1],clicked_button,&rotation);
                //copy the rotation to the shared memory
                copy_rotation(spiled_mem_base,rotation);
            }
            if (clicked_button < 0) {
                darken_button = clicked_button; // saving which button was pressed
                click_time = now;
                clicked = 1;
                //we only clicked the specific button
                save_knob(hardware_pixels,&rotation,buttons_positions,spiled_mem_base, clicked_button);
            }
            //move from where we compute the rotation
            clicked_x = mouse_x;
            clicked_y = mouse_y;
        }
        // Delay ~16ms (60 FPS)
        SDL_Delay(16);
    }

    // Clean up
    free(screen_pixels);
    free(hardware_pixels);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

/**
 * render hardware pixels and screen pixels(lcd) on top
 * @param renderer
 * @param screen_pixels
 * @param hardware_pixels
 */
void sdl_render_frame(SDL_Renderer* renderer,const uint16_t* screen_pixels,const uint32_t* hardware_pixels) {
    //create texture for the screen
    static SDL_Texture* texture_16bit = NULL;
    static SDL_Texture* texture_32bit = NULL;
    if (texture_16bit == NULL) {
        texture_16bit = sdl_create_16bit_texture(renderer);
        texture_32bit = sdl_create_32bit_texture(renderer);
    }

    //define where should be the screen rendered
    //if not specified, sdl will stretch the texture to full window
    SDL_Rect screen_rect;
    screen_rect.x = (WINDOW_WIDTH - SCREEN_WIDTH) / 2;
    screen_rect.y = SCREEN_OFFSET_Y;
    screen_rect.w = SCREEN_WIDTH;
    screen_rect.h = SCREEN_HEIGHT;

    //update the texture with pixels
    sdl_update_16bit_texture(texture_16bit,screen_pixels);
    sdl_update_32bit_texture(texture_32bit,hardware_pixels);
    SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture_32bit, NULL, NULL);
    SDL_RenderCopy(renderer, texture_16bit, NULL, &screen_rect);

    SDL_RenderPresent(renderer);
}

SDL_Texture* sdl_create_16bit_texture(SDL_Renderer* renderer) {
    SDL_Texture* texture = SDL_CreateTexture(renderer,
       SDL_PIXELFORMAT_RGB565,
       SDL_TEXTUREACCESS_STREAMING,
       SCREEN_WIDTH, SCREEN_HEIGHT);
    return texture;
}

void sdl_update_16bit_texture(SDL_Texture* texture,const uint16_t* pixels) {
    SDL_UpdateTexture(texture,NULL,pixels,SCREEN_WIDTH * sizeof(uint16_t));
}

SDL_Texture* sdl_create_32bit_texture(SDL_Renderer* renderer) {
    SDL_Texture* texture = SDL_CreateTexture(renderer,SDL_PIXELFORMAT_RGBA8888,SDL_TEXTUREACCESS_STREAMING,
       WINDOW_WIDTH, WINDOW_HEIGHT);
    return texture;
}

/**
 * updates texture
 * @param texture
 * @param pixels
 */
void sdl_update_32bit_texture(SDL_Texture* texture,const uint32_t* pixels) {
    SDL_UpdateTexture(texture,NULL,pixels,WINDOW_WIDTH * sizeof(uint32_t)); //pitch is number of bytes per row
}

/**
 * return index of the pressed button, based on distance from all the buttons
 * 0-> no button, buttons start with 1
 * @param coordinate_x
 * @param coordinate_y
 * @param buttons_positions
 * @param radius
 * @param rotation
 * @return
 */
int get_pressed_button(const int coordinate_x,const int coordinate_y,int** buttons_positions,const int radius, uint32_t rotation) {
    for (int i = 0; i < 3; i++) {
        const int button_x = buttons_positions[i][0];
        const int button_y = buttons_positions[i][1];
        const double distance = sqrt((coordinate_x - button_x) * (coordinate_x - button_x) + (coordinate_y - button_y) * (coordinate_y - button_y));
        if (distance <= radius) {
            //we clicked inside this button
            //check if we clicked the button body or the rotation circle
            rotation = (rotation >> (2-i)*8)&0xFF; //get current rotation of the knob
            const double radians = (rotation / 255.0) * 2 * M_PI; // convert to radians
            int indicator_offset_x = 0;
            int indicator_offset_y = INDICATOR_CIRCLE_OFFSET_FROM_CENTER;
            rotation_matrix(&indicator_offset_x,&indicator_offset_y,radians); // move the offset
            //move the offset to the button position, we will get the global coordinate of the smaller circle
            indicator_offset_x += button_x;
            indicator_offset_y += button_y;
            const double distance_indicator = sqrt((coordinate_x - indicator_offset_x) * (coordinate_x - indicator_offset_x) + (coordinate_y - indicator_offset_y) * (coordinate_y - indicator_offset_y));

            if (distance_indicator <= INDICATOR_CIRCLE_RADIUS) {
                //clicked inside the indicator circle -> wants to rotate
                return i+1;
            }
            return -(i+1); //negative values for click only
        }
    }
    return 0;
}

/**
 * copy pixels from the shared memory into local buffer for the screen
 * @param pixels
 * @param copy_pixels
 * @param shared_mutex
 */
void copy_lcd_pixels(uint16_t* pixels, uint16_t* copy_pixels) {
    const int pixel_count = SCREEN_WIDTH * SCREEN_HEIGHT;
    for (int i = 0; i < pixel_count; i++) {
        copy_pixels[i] = pixels[i];
    }
}

/**
 * copy rotation int to the shared memory
 * @param memory_base
 * @param rotation
 */
void copy_rotation(volatile unsigned char* memory_base, const uint32_t rotation) {
    volatile uint32_t* rotation_pointer = (uint32_t*)(memory_base + SPILED_REG_KNOBS_8BIT_o);
    *rotation_pointer = rotation;
}


void save_knob(uint32_t *pixels, uint32_t *rotation, int** buttons_position, volatile unsigned char* memory_base, int knob){
    uint32_t value = *rotation;

    if (knob == -1) {
        value |= 0x01000000;
    }
    if (knob == -2) {
        value |= 0x02000000;
    }
    if (knob == -3) {
        value |= 0x04000000;
    }

    *rotation = value;

    volatile uint32_t* knob_pointer = (uint32_t*)(memory_base + SPILED_REG_KNOBS_8BIT_o);
    *knob_pointer = value;


    change_color_knob(pixels, value, buttons_position, knob);
}

void delete_knob(uint32_t rotation, volatile unsigned char* memory_base){
    volatile uint32_t* knob_pointer = (uint32_t*)(memory_base + SPILED_REG_KNOBS_8BIT_o);
    *knob_pointer = rotation;
}


void change_color_knob(uint32_t *pixels, uint32_t rotation, int** buttons_position, int knob){
    uint32_t red = 0xFF0000FF, green = 0xFF00FF, blue = 0xFFFF;

    if (knob == -1) {
        red = 0x800000FF;
    }
    if (knob == -2) {
        green = 0x008000FF;
    }
    if (knob == -3) {
        blue = 0x000080FF;
    }

    draw_buttons(pixels, rotation, buttons_position, red, green, blue);
}
