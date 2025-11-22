#include "cmac.h"
#include <stdio.h>
#include "xparameters.h"
#include <xil_io.h>
void init_cmac(){
    printf("initializing cmac\n");
    Xil_Out32(XPAR_CMAC_USPLUS_0_BASEADDR+0x0000, 0x01);
    Xil_Out32(XPAR_CMAC_USPLUS_0_BASEADDR+0x0014, 1);
    Xil_Out32(XPAR_CMAC_USPLUS_0_BASEADDR+0x000c, 1);
    Xil_Out32(XPAR_CMAC_USPLUS_0_BASEADDR+0x1000, 0x0007);
    Xil_Out32(XPAR_CMAC_USPLUS_0_BASEADDR+0x107C, 0x0003);
    printf("initializing cmac done\n");
}

