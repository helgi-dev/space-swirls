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

#ifndef MZAPO_PHYS_H
#define MZAPO_PHYS_H

#include <sys/types.h>

#ifdef EMULATOR
#include <stdio.h>

#include "mzapo_regs.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

void *map_phys_address(off_t region_base, size_t region_size, int opt_cached);


#ifdef EMULATOR

#define LCD_SHARED_NAME ".lcd_shared_mem"
#define SPILED_SHARED_NAME ".spiled_shared_mem"

#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 320

extern void* spiled_mem;
extern void* lcd_mem;

typedef struct {
    unsigned char data[480*320*sizeof(uint16_t)];
} lcd_shared_mem;

typedef struct {
    unsigned char data[SPILED_REG_SIZE];
} spiled_reg_mem;

//pointers to the shared mem
extern lcd_shared_mem* lcd_shared;
extern spiled_reg_mem* spiled_shared;
//file descriptors
extern int lcd_fd;
extern int spiled_fd;
#endif


#ifdef __cplusplus
} /* extern "C"*/
#endif

#endif  /*MZAPO_PHYS_H*/
