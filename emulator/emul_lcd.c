//
// Created by Jirka Bittner on 22.04.2025.
//

#include "emul_lcd.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <sys/mman.h>
#include <sys/stat.h>        // For mode constants
#include <fcntl.h>           // For O_* constants
#include <pthread.h>
#include <unistd.h>

#include "mzapo_regs.h"
#include "emulator_defs.h"
#include "emul_lcd.h"


void* spiled_mem = NULL;
void* lcd_mem = NULL;

typedef struct {
    unsigned char data[480*320*sizeof(uint16_t)];
} lcd_shared_mem;

typedef struct {
    unsigned char data[SPILED_REG_SIZE];
} spiled_reg_mem;

//pointers to the shared mem
lcd_shared_mem* lcd_shared = NULL;
spiled_reg_mem* spiled_shared = NULL;
//file descriptors
int lcd_fd = -1;
int spiled_fd = -1;

void close_shared_file();
void close_unlink_shared_file();
void close_unlink_spiled();
void close_unlink_lcd();
void parlcd_write_command(unsigned char cmd) {

}

static int offset = 0;
void write_data_to_lcd(uint16_t* lcd_mem,const uint16_t data) {
    //save the data
    lcd_mem[offset++] = data;
    if (offset >= SCREEN_WIDTH * SCREEN_HEIGHT) {
        offset = 0;
    }
}

/**
 * write data to the lcd screen
 * @param parlcd_mem_base
 * @param data
 */
void parlcd_write_data_emul(unsigned char *parlcd_mem_base, uint16_t data)
{
  write_data_to_lcd((uint16_t*)&parlcd_mem_base[PARLCD_REG_DATA_o], data);
}

void parlcd_write_data2x_emul(unsigned char *parlcd_mem_base, uint32_t data)
{
  uint16_t* data_p = (uint16_t*)&data;
  write_data_to_lcd((uint16_t*)&parlcd_mem_base[PARLCD_REG_DATA_o], data_p[0]);
  write_data_to_lcd((uint16_t*)&parlcd_mem_base[PARLCD_REG_DATA_o], data_p[1]);
}

void parlcd_hx8357_init_emul(unsigned char *parlcd_mem_base) {
  if (lcd_shared == NULL) {
    fprintf(stderr, "ERROR parlcd_hx8357_init: emulator is not initialized\n");
  }
}

/**
 * returns pointer to the shared memory between processes
 * @param region_base
 * @param region_size
 * @param opt_cached
 * @return
 */
void *map_phys_address_emul(off_t region_base, size_t region_size, int opt_cached) {
    //parlcd_mem_base = map_phys_address(PARLCD_REG_BASE_PHYS, PARLCD_REG_SIZE, 0);
    if (region_base == PARLCD_REG_BASE_PHYS) {
        //open shared file
        while(1){
            //try until it opens
            lcd_fd = shm_open(LCD_SHARED_NAME, O_RDWR, 0666);
            if (lcd_fd >= 0) {
                break;
            }
            usleep(10000);
        }
        printf("mapped lcd\n");
        //set the file size
        //map the file to the memory
        lcd_shared = mmap(NULL, sizeof(lcd_shared_mem),
                                  PROT_READ | PROT_WRITE, MAP_SHARED, lcd_fd, 0);
        //when closing the program close the file
        atexit(close_shared_file);
        return lcd_shared->data;
    }
    if (region_base == SPILED_REG_BASE_PHYS) {
        while(1){
            spiled_fd = shm_open(SPILED_SHARED_NAME, O_RDWR, 0666);
            if (spiled_fd >= 0) {
                break;
            }
            usleep(10000);
        }
        printf("mapped led\n");
        spiled_shared = mmap(NULL, sizeof(spiled_reg_mem),
                                PROT_READ | PROT_WRITE, MAP_SHARED, spiled_fd, 0);
        //when closing the program close the file
        atexit(close_shared_file);
        return spiled_shared->data;
    }
    //default case
    return malloc(region_size);
}

/**
 * opens a file for sharing memory between the emulator and control program
 * @param region_base
 * @return
 */
void* create_shared_mem_emul(off_t region_base) {
    if (region_base == PARLCD_REG_BASE_PHYS) {
        //open shared file
        int open_tries = 1;
        while (1) {
            lcd_fd = shm_open(LCD_SHARED_NAME, O_CREAT | O_RDWR, 0600);
            if (lcd_fd < 0) {
                perror("lcd fd shm_open");
                exit(1);
            }
            //set the file size
            if (ftruncate(lcd_fd, sizeof(lcd_shared_mem)) == -1) {
                perror("ftruncate");
                //try to reopen the file
                close_unlink_lcd();
                if (open_tries <= 0) {
                    exit(EXIT_FAILURE);
                }
                open_tries--;
                continue;
            }
            break;
        }
        //map the file to the memory
        lcd_shared = mmap(NULL, sizeof(lcd_shared_mem),
                                  PROT_READ | PROT_WRITE, MAP_SHARED, lcd_fd, 0);
        //when closing the program close the file
        signal(SIGINT, close_unlink_shared_file);
        signal(SIGQUIT, close_unlink_shared_file);
        signal(SIGKILL, close_unlink_shared_file);
        signal(SIGSEGV, close_unlink_shared_file);
        atexit(close_unlink_shared_file);
        return lcd_shared->data;
    }
    if (region_base == SPILED_REG_BASE_PHYS) {
        int open_tries = 1;
        while (1) {
            spiled_fd = shm_open(SPILED_SHARED_NAME, O_CREAT | O_RDWR, 0666);
            if (spiled_fd < 0) {
                perror("spiled fd shm_open");
                exit(1);
            }
            //set the file size
            if (ftruncate(spiled_fd, sizeof(spiled_reg_mem)) == -1) {
                perror("ftruncate");
                close_unlink_spiled();
                //try again
                if (open_tries <= 0) {
                    exit(EXIT_FAILURE);
                }
                open_tries--;
                continue;
            }
            break;
        }
        //map the file to the memory
        spiled_shared = mmap(NULL, sizeof(spiled_reg_mem),
                                  PROT_READ | PROT_WRITE, MAP_SHARED, spiled_fd, 0);
        //when closing the program close the file
        atexit(close_unlink_shared_file);
        return spiled_shared->data;
    }
    return NULL;
}
void close_unlink_lcd() {
    shm_unlink(LCD_SHARED_NAME);
    close(lcd_fd);
}
void close_unlink_spiled() {
    shm_unlink(SPILED_SHARED_NAME);
    close(spiled_fd);
}
void close_unlink_shared_file() {
    close_unlink_lcd();
    close_unlink_spiled();
}
void close_shared_file() {
    close(lcd_fd);
    close(spiled_fd);
}
