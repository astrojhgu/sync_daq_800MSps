/******************************************************************************
* Copyright (C) 2023 Advanced Micro Devices, Inc. All Rights Reserved.
* SPDX-License-Identifier: MIT
******************************************************************************/
/*
 * helloworld.c: simple test application
 *
 * This application configures UART 16550 to baud rate 9600.
 * PS7 UART (Zynq) is not initialized by this application, since
 * bootrom/bsp configures it to baud rate 115200
 *
 * ------------------------------------------------
 * | UART TYPE   BAUD RATE                        |
 * ------------------------------------------------
 *   uartns550   9600
 *   uartlite    Configurable only in HW design
 *   ps7_uart    115200 (configured by bootrom/bsp)
 */

#include <stdio.h>
#include <xil_io.h>
#include "lmk04828/lmk04828.h"
#include "cmac.h"
#include "sleep.h"
#include "xparameters.h"
#include "xilfpga.h"
#include "xilfpga_pcap.h"

#include "xspips.h"		/* SPI device driver */
#include "xil_printf.h"
#include "pl_fw_version.h"

#define __BAREMETAL__
#include <xrfdc.h>


#define RFDC_DEVICE_ID 0

void XFpga_PsPlGpioResetsLow(void);
void XFpga_PsPlGpioResetsHigh(void);

#define RFDC_DEVICE_ID 	0

int RFdcMTS_Example(u16 RFdcDeviceId);

void show_cmac_state();


static XRFdc RFdcInst;      /* RFdc driver instance */



int main()
{
    //init_platform();
    init_lmk04828();
    XFpga_PsPlGpioResetsLow();
    msleep(100);
    XFpga_PsPlGpioResetsHigh();


    print_fw_version();
    
    init_cmac();

    

    sleep(5);


    int Status;

    Status = RFdcMTS_Example(RFDC_DEVICE_ID);
	if (Status != XRFDC_SUCCESS) {
		printf("MTS Example Test failed\r\n");
		return XRFDC_FAILURE;
	}

	printf("Successfully ran MTS Example\r\n");
	//return XRFDC_SUCCESS;
    
    show_cmac_state();

    //cleanup_platform();
    return 0;
}


int RFdcMTS_Example(u16 RFdcDeviceId)
{
	int status, status_adc, i;
	u32 factor;
	XRFdc_Config *ConfigPtr;
	XRFdc *RFdcInstPtr = &RFdcInst;
#ifndef __BAREMETAL__
	struct metal_device *deviceptr;
#endif

	struct metal_init_params init_param = METAL_INIT_DEFAULTS;

	if (metal_init(&init_param)) {
		printf("ERROR: Failed to run metal initialization\n");
		return XRFDC_FAILURE;
	}
	metal_set_log_level(METAL_LOG_DEBUG);
    ConfigPtr = XRFdc_LookupConfig(RFdcDeviceId);
    if (ConfigPtr == NULL) {
		return XRFDC_FAILURE;
	}

#ifndef __BAREMETAL__
	status = XRFdc_RegisterMetal(RFdcInstPtr, RFdcDeviceId, &deviceptr);
	if (status != XRFDC_SUCCESS) {
		return XRFDC_FAILURE;
	}
#endif

    status = XRFdc_CfgInitialize(RFdcInstPtr, ConfigPtr);
    if (status != XRFDC_SUCCESS) {
        printf("RFdc Init Failure\n\r");
    }

    for(int i=0;i<4;++i){
        status = XRFdc_Reset(RFdcInstPtr, XRFDC_ADC_TILE, i);
        if (status != XRFDC_SUCCESS) {
            printf("RFdc Reset Failure\n\r");
        }
    }

    

    printf("=== RFdc Initialized - Running Multi-tile Sync ===\n");

    XRFdc_IPStatus IPStatus = { 0 };

    for(int i=0;i<4;++i){
        while(1){
            XRFdc_GetIPStatus(RFdcInstPtr, &IPStatus);
            if(IPStatus.ADCTileStatus[i].TileState==0x0f){
                break;
            }
        }
    }

    XRFdc_GetIPStatus(RFdcInstPtr, &IPStatus);
    for(int i=0;i<4;++i){
        printf("tile %d\n", i);
        printf("enabled state: %x\n", IPStatus.ADCTileStatus[i].IsEnabled);
        printf("tile state: %x\n", IPStatus.ADCTileStatus[i].TileState);
        printf("block state: %x\n", IPStatus.ADCTileStatus[i].BlockStatusMask);
        printf("pwr state: %x\n", IPStatus.ADCTileStatus[i].PowerUpState);
        printf("pll state: %x\n", IPStatus.ADCTileStatus[i].PLLState);
        printf("===");
    }



    /* ADC MTS Settings */
    XRFdc_MultiConverter_Sync_Config ADC_Sync_Config;

    
    printf("\n=== Run ADC Sync ===\n");

    /* Initialize ADC MTS Settings */
    XRFdc_MultiConverter_Init (&ADC_Sync_Config, 0, 0, XRFDC_TILE_ID0);
    ADC_Sync_Config.Tiles = 0xF;	/* Sync ADC tiles 0, 1, 2, 3 */

    status_adc = XRFdc_MultiConverter_Sync(RFdcInstPtr, XRFDC_ADC_TILE,
					&ADC_Sync_Config);
    if(status_adc == XRFDC_MTS_OK){
	printf("INFO : ADC Multi-Tile-Sync completed successfully\n");
    }else{
		printf("ERROR : ADC Multi-Tile-Sync did not complete successfully. Error code is %u \n",status_adc);
		return status_adc;
    }

    /*
     * Report Overall Latency in T1 (Sample Clocks) and
     * Offsets (in terms of PL words) added to each FIFO
     */
     printf("\n\n=== Multi-Tile Sync Report ===\n");
     
     for(i=0; i<4; i++) {
         if((1<<i)&ADC_Sync_Config.Tiles) {
                 XRFdc_GetDecimationFactor(RFdcInstPtr, i, 0, &factor);
                 printf("ADC%d: Latency(T1) =%3d, Adjusted Delay"
				 "Offset(T%d) =%3d\n", i, ADC_Sync_Config.Latency[i],
						 factor, ADC_Sync_Config.Offset[i]);
         }
     }

    return XRFDC_MTS_OK;
}


void show_cmac_state(){
    uint64_t total_tx_good_pkts=0;
    uint64_t total_tx_good_bytes=0;

    uint64_t total_tx_pkts=0;
    uint64_t total_tx_bytes=0;

    uint64_t total_rx_pkts=0;
    uint64_t total_rx_bytes=0;

    uint64_t total_tx_bad_fcs=0;

    for(uint64_t i=0;;++i){
        //printf("Hello World %d\n\r", i);
        
        //print("Successfully ran Hello World application\r\n");
        
        Xil_Out32(XPAR_CMAC_USPLUS_0_BASEADDR+0x02b0, 1);
        u32 rx_cnt=Xil_In32(XPAR_CMAC_USPLUS_0_BASEADDR+0x0610 );
        total_rx_pkts+=rx_cnt;

        u32 rx_bytes=Xil_In32(XPAR_CMAC_USPLUS_0_BASEADDR+0x0620 );
        total_rx_bytes+=rx_bytes;
        
        u32 tx_good_cnt=Xil_In32(XPAR_CMAC_USPLUS_0_BASEADDR+0x0508 );
        total_tx_good_pkts+=tx_good_cnt;
        
        u32 tx_good_bytes=Xil_In32(XPAR_CMAC_USPLUS_0_BASEADDR+0x0518 );
        total_tx_good_bytes+=tx_good_bytes;


        u32 tx_cnt=Xil_In32(XPAR_CMAC_USPLUS_0_BASEADDR+0x0500 );
        total_tx_pkts+=tx_cnt;
        
        u32 tx_bytes=Xil_In32(XPAR_CMAC_USPLUS_0_BASEADDR+0x0510 );
        total_tx_bytes+=tx_bytes;
        
        //led_stat+=1;

        u32 tx_bad_fcs=Xil_In32(XPAR_CMAC_USPLUS_0_BASEADDR+0x05b8);
        total_tx_bad_fcs+=tx_bad_fcs;

        if (i%100==0){        
            printf("No. %lu\n\r", i);
            printf("rxc=%u rxb=%u k=%f\n", rx_cnt, rx_bytes, (float)rx_bytes/(float)rx_cnt);
            printf("good txc=%u good txb=%u k=%f\n", tx_good_cnt, tx_good_bytes, (float)tx_good_bytes/(float)tx_good_cnt);
            printf("____ txc=%u ____ txb=%u k=%f\n", tx_cnt, tx_bytes, (float)tx_bytes/(float)tx_cnt);
            printf("total txc=%lu txb=%lu k=%f\n", total_tx_good_pkts, total_tx_good_bytes, (double)total_tx_good_bytes/(double)total_tx_good_pkts);
            
            printf("total txc=%lu txb=%lu k=%f\n", total_tx_pkts, total_tx_bytes, (double)total_tx_bytes/(double)total_tx_pkts);

            printf("total rxc=%lu rxb=%lu k=%f\n", total_rx_pkts, total_rx_bytes, (double)total_rx_bytes/(double)total_rx_pkts);
            printf("bad fcs=%lu\n", total_tx_bad_fcs);
            
        }
        //sleep(100);
        msleep(10);
    }

}