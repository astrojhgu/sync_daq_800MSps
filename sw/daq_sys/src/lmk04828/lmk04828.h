#ifndef LMK04848_HPP
#define LMK04848_HPP

/*
 * lmk04828.h
 *
 *  Created on: 2025��3��6��
 *      Author: agh
 */
//#include "../devices/platform_drivers.h"
#include "xspips.h"		/* SPI device driver */

#include <stdint.h>
#include <stdio.h>
#include "../gpio.h"

typedef enum {
    NotLocked=0,
    Locked=1    
}LockState;

extern XSpiPs SpiInstance;

typedef XSpiPs spi_device;
int32_t spi_write24(spi_device *spi, uint32_t val);
int32_t spi_write32(spi_device *spi, uint32_t val);
int32_t lmk04828_spi_readm(spi_device *spi, uint32_t reg,uint8_t *rbuf);
int32_t lmk04828_spi_write(spi_device *spi, uint32_t val);
int32_t lmk04828_spi_read(spi_device *spi, uint32_t reg);
int32_t lmk04828_set_sysref_req_mode(spi_device *spi);
int32_t lmk04828_set_sysref_continuous_mode(spi_device *spi);
int32_t lmk04828_set_sysref_pulse_mode(spi_device *spi,uint32_t pluse_cnt);
int32_t lmk04828_config(spi_device *spi, uint32_t freq);
void init_spi();
LockState init_lmk04828(ClockSource cs);
u32 is_locked();
#endif