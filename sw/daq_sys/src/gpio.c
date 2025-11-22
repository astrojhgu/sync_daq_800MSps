#include "xparameters.h"
#include "xgpiops.h"
#include "xstatus.h"
#include "xplatform_info.h"
#include <xil_printf.h>
#include "gpio.h"

void set_pps_sel(PpsSource s){
    if (s==GPS_PPS){
        Xil_Out32(XPAR_AXI_GPIO_2_BASEADDR, 0);
    }else{
        Xil_Out32(XPAR_AXI_GPIO_2_BASEADDR, 1);
    }
    xil_printf("pps sel: %d\n", Xil_In32(XPAR_AXI_GPIO_2_BASEADDR));
}

void set_clk_sel(ClockSource s)
{
    int Status;
	XGpioPs_Config *ConfigPtr;
    XGpioPs Gpio;	/* The driver instance for GPIO Device. */
    
    ConfigPtr = XGpioPs_LookupConfig(XPAR_XGPIOPS_0_BASEADDR);

    Status = XGpioPs_CfgInitialize(&Gpio, ConfigPtr,
				       ConfigPtr->BaseAddr);
	if (Status != XST_SUCCESS) {
		return;
	}

    int sel0=s&0x01;
    int sel1=(s>>1)&0x01;

    printf("set stat: %d %d\n",sel0,sel1);

    XGpioPs_SetDirectionPin(&Gpio, 33, 1);
	XGpioPs_SetOutputEnablePin(&Gpio, 33, 1);
    XGpioPs_WritePin(&Gpio, 33, sel0);

    XGpioPs_SetDirectionPin(&Gpio, 34, 1);
	XGpioPs_SetOutputEnablePin(&Gpio, 34, 1);
    XGpioPs_WritePin(&Gpio, 34, sel1);

    int s0=XGpioPs_ReadPin(&Gpio, 33);
    int s1=XGpioPs_ReadPin(&Gpio, 34);
    printf("Pin stat: %d %d\n",s0,s1);  
}

void set_bit_shift(uint32_t s){
    Xil_Out32(XPAR_AXI_GPIO_3_BASEADDR, s);
}