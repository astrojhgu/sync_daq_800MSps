#include "xil_printf.h"
#include <xil_io.h>

#define __BAREMETAL__
#include <xrfdc.h>
#define RFDC_DEVICE_ID 0
static XRFdc RFdcInst;      /* RFdc driver instance */
int init_rfdc()
{
    Xil_Out32(XPAR_RFDC0_BASEADDR+0x0004, 1);
	u16 RFdcDeviceId=RFDC_DEVICE_ID;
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

	// for(int i=0;i<4;++i){
    //     status = XRFdc_Reset(RFdcInstPtr, XRFDC_ADC_TILE, i);
    //     if (status != XRFDC_SUCCESS) {
    //         printf("RFdc Reset Failure\n\r");
    //     }
    // }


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
    XRFdc_MultiConverter_Init (&ADC_Sync_Config, 0, 0, XRFDC_TILE_ID1);
    ADC_Sync_Config.Target_Latency=260;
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

#undef __BAREMETAL__
