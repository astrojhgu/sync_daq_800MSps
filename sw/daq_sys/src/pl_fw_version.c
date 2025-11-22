#include <xil_io.h>
#include "xil_printf.h"
#include <stdio.h>

u32 get_fw_version(){
    u32 usr_access=Xil_In32(XPAR_FW_VERSION_0_BASEADDR);
    printf("fw version=%x\n", usr_access);
    u32 day     = (usr_access >> 27) & 0x1F;
    u32 month   = (usr_access >> 23) & 0x0F;
    u32 year    = (usr_access >> 17) & 0x3F;
    u32 hour    = (usr_access >> 12) & 0x1F;
    u32 minute  = (usr_access >> 6)  & 0x3F;
    u32 second  = usr_access & 0x3F;

    printf("Created time: %u--%02u--%02u %02u:%02u:%02u\n", 2000+year, month, day, hour, minute, second);
    return usr_access;
}

void print_fw_version(){
    u32 usr_access=Xil_In32(XPAR_FW_VERSION_0_BASEADDR);
    printf("fw version=%x\n", usr_access);
    u32 day     = (usr_access >> 27) & 0x1F;
    u32 month   = (usr_access >> 23) & 0x0F;
    u32 year    = (usr_access >> 17) & 0x3F;
    u32 hour    = (usr_access >> 12) & 0x1F;
    u32 minute  = (usr_access >> 6)  & 0x3F;
    u32 second  = usr_access & 0x3F;

    printf("Created time: %u--%02u--%02u %02u:%02u:%02u\n", 2000+year, month, day, hour, minute, second);
}

