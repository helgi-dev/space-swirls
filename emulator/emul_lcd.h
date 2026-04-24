//
// Created by Jirka Bittner on 22.04.2025.
// Updated Petr Stepan 2026
//

#ifndef EMUL_LCD_H
#define EMUL_LCD_H
#include <stdint.h>
#ifdef __linux__
#include <sys/types.h>
#include <stddef.h>
#include <signal.h> 
#include <pthread.h> 
#endif // linux
#ifdef __APPLE__
#include <sys/_types/_off_t.h>
#include <sys/_types/_size_t.h>
#endif

#define LCD_SHARED_NAME ".lcd_shared_mem"
#define SPILED_SHARED_NAME ".spiled_shared_mem"

void parlcd_write_data_emul(unsigned char *parlcd_mem_base, uint16_t data);
void parlcd_write_data2x_emul(unsigned char *parlcd_mem_base, uint32_t data);
void parlcd_hx8357_init_emul(unsigned char *parlcd_mem_base);
void *map_phys_address_emul(off_t region_base, size_t region_size, int opt_cached);
void* create_shared_mem_emul(off_t region_base);

#endif //EMUL_LCD_H
