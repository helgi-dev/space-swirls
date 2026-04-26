/*******************************************************************
  Simple program to check LCD functionality on MicroZed
  based MZ_APO board designed by Petr Porazil at PiKRON

  mzapo_phys.h      - mapping of the physical address to process

  (C) Copyright 2017 by Pavel Pisa
      e-mail:   pisa@cmp.felk.cvut.cz
      homepage: http://cmp.felk.cvut.cz/~pisa
      company:  http://www.pikron.com/
      license:  any combination of GPL, LGPL, MPL or BSD licenses

 *******************************************************************/

#define _POSIX_C_SOURCE 200112L

#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <stdint.h>
#include <stdlib.h>

#include "mzapo_phys.h"

const char *map_phys_memdev="/dev/mem";

#ifdef EMULATOR

void* spiled_mem = NULL;
void* lcd_mem = NULL;

//pointers to the shared mem
lcd_shared_mem* lcd_shared = NULL;
spiled_reg_mem* spiled_shared = NULL;
//file descriptors
int lcd_fd = -1;
int spiled_fd = -1;

void close_shared_file() {
  if (lcd_fd>=0) { 
    close(lcd_fd);
  }
  if (spiled_fd>=0) {
    close(spiled_fd);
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
            sleep(1);
        }
        fprintf(stderr, "mapped lcd\n");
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
            sleep(1);
        }
        fprintf(stderr, "mapped led\n");
        spiled_shared = mmap(NULL, sizeof(spiled_reg_mem),
                                PROT_READ | PROT_WRITE, MAP_SHARED, spiled_fd, 0);
        //when closing the program close the file
        atexit(close_shared_file);
        return spiled_shared->data;
    }
    //default case
    fprintf(stderr, "mapping unknown phys addres\n");
    return malloc(region_size);
}
#endif


void *map_phys_address(off_t region_base, size_t region_size, int opt_cached)
{
#ifdef EMULATOR
  return (void*)map_phys_address_emul(region_base, region_size, opt_cached);
#else
  unsigned long mem_window_size;
  unsigned long pagesize;
  unsigned char *mm;
  unsigned char *mem;
  int fd;

  fd = open(map_phys_memdev, O_RDWR | (!opt_cached? O_SYNC: 0));
  if (fd < 0) {
    fprintf(stderr, "cannot open %s\n", map_phys_memdev);
    return NULL;
  }

  pagesize=sysconf(_SC_PAGESIZE);

  mem_window_size = ((region_base & (pagesize-1)) + region_size + pagesize-1) & ~(pagesize-1);

  mm = (unsigned char *)mmap(NULL, mem_window_size, PROT_WRITE|PROT_READ,
              MAP_SHARED, fd, region_base & ~(pagesize-1));
  mem = mm + (region_base & (pagesize-1));

  if (mm == MAP_FAILED) {
    fprintf(stderr,"mmap error\n");
    return NULL;
  }

  return (void *)mem;
#endif
}
