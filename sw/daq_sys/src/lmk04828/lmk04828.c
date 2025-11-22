
/*
 *  lmk04828.c
 *
 */
#include "lmk04828.h"
#include "lmk04828_reg.h"
#include "sleep.h"
#include <stdint.h>
#include <stdio.h>
#include <xspips.h>
#include "../gpio.h"
XSpiPs SpiInstance;
int spi_initialized=0;

int32_t spi_write_and_read(spi_device *dev,
							uint8_t *data,
							uint8_t bytes_number)
{
        return XSpiPs_PolledTransfer(dev, data, data, bytes_number);        
}



//spi write three bytes
int32_t spi_write24(spi_device *spi, uint32_t val) {
	uint8_t buf[3];
	int32_t ret;
	uint32_t cmd = val;

	buf[0] = cmd >> 16;
	buf[1] = cmd >> 8;
	buf[2] = cmd & 0xFF;

	ret = spi_write_and_read(spi, buf, 3);
	return ret;
}
//spi write four bytes
int32_t spi_write32(spi_device *spi, uint32_t val) {
	uint8_t buf[4];
	int32_t ret;
	uint32_t cmd = val;

	buf[0] = cmd >> 24;
	buf[1] = cmd >> 16;
	buf[2] = cmd >> 8;
	buf[3] = cmd & 0xFF;

	ret = spi_write_and_read(spi, buf, 4);
	return ret;
}


int32_t lmk04828_spi_readm(spi_device *spi, uint32_t reg,uint8_t *rbuf)
{
	uint8_t buf[3];
	int32_t ret;
	uint16_t cmd;

	cmd = 0x8000 | (reg & 0x1FFF);
	buf[0] = cmd >> 8;
	buf[1] = cmd & 0xFF;
	buf[2] = 0;
	ret = spi_write_and_read(spi, buf, 3);
	*rbuf=buf[2];
	return ret;
}


int32_t lmk04828_spi_write(spi_device *spi, uint32_t val) {
	return spi_write24(spi,val);
}

int32_t lmk04828_spi_read(spi_device *spi, uint32_t reg)
{
	uint8_t buf;
	int32_t ret;

	ret = lmk04828_spi_readm(spi, reg, &buf);
	if (ret < 0)
		return ret;
	return buf;
}

void init_spi(){
	if(spi_initialized){
		return;
	}


	s32 Status;
	XSpiPs_Config *SpiConfig;
	
	SpiConfig = XSpiPs_LookupConfig(XPAR_SPI1_BASEADDR);
    if (NULL == SpiConfig) {
		printf("SPI init failed 0\n");
	}else{
        printf("spi succeeded 0\n");
    }

    Status = XSpiPs_CfgInitialize(&SpiInstance, SpiConfig,
				      SpiConfig->BaseAddress);

    if (Status != XST_SUCCESS) {
        printf("SPI initial failed 1\n");
    }else{
        printf("spi succeeded 1\n");
    }

    Status = XSpiPs_SelfTest(&SpiInstance);
	if (Status != XST_SUCCESS) {
		printf("SPI initial failed 2\n");
	}else{
        printf("spi succeeded 2\n");
    }

    Status = XSpiPs_SetOptions(&SpiInstance, XSPIPS_MASTER_OPTION |
			  XSPIPS_FORCE_SSELECT_OPTION);

    if (Status != XST_SUCCESS) {
		printf("SPI initial failed 3\n");
	}else{
        printf("spi succeeded 3\n");
    }

    Status = XSpiPs_SetClkPrescaler(&SpiInstance, XSPIPS_CLK_PRESCALE_64);
    if (Status != XST_SUCCESS) {
		printf("SPI initial failed 4\n");
	}else{
        printf("spi succeeded 4\n");
    }
    
    Status = XSpiPs_SetSlaveSelect(&SpiInstance, 0);
    if (Status != XST_SUCCESS) {
		printf("SPI initial failed 5\n");
	}else{
        printf("spi succeeded 5\n");
    }
	spi_initialized=1;
}


LockState init_lmk04828(ClockSource cs)
{
	set_clk_sel(cs);
	//set_clk_sel(EXT_10M);
	init_spi();	
	for(int i=0;i<N_LMK04828_REGS;++i){
        s32 status =  lmk04828_spi_write(&SpiInstance, lmk04828_reg[i]);
        if (status != XST_SUCCESS) {
            printf("SPI initial failed 6\n");
        }else{
            //printf("spi succeeded 6\n");
        }
		msleep(1);
    }

	lmk04828_spi_write(&SpiInstance, 0x018201);
    lmk04828_spi_write(&SpiInstance, 0x018301);
    lmk04828_spi_write(&SpiInstance, 0x018200);
    lmk04828_spi_write(&SpiInstance, 0x018300);
    
    
    for(int i=0;i<10;++i)
    {
        sleep(1);
        s32 locked1=lmk04828_spi_read(&SpiInstance, 0x182);
        s32 locked2=lmk04828_spi_read(&SpiInstance, 0x183);
        
        if((locked1&0x02)&&(locked2&0x02)){
			printf("locked:%x %x\n", locked1, locked2);
            return Locked;
        }
    }
	printf("not locked\n");
	return NotLocked;
}


u32 is_locked(){
	lmk04828_spi_write(&SpiInstance, 0x018201);
    lmk04828_spi_write(&SpiInstance, 0x018301);
    lmk04828_spi_write(&SpiInstance, 0x018200);
    lmk04828_spi_write(&SpiInstance, 0x018300);
    
    
    
	s32 locked1=lmk04828_spi_read(&SpiInstance, 0x182);
	s32 locked2=lmk04828_spi_read(&SpiInstance, 0x183);
	printf("locked:%x %x\n", locked1, locked2);
        
    return 0x0c+((locked1&0x02)?2:0)+((locked2&0x02)?1:0);
}
