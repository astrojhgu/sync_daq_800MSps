#ifndef GPIO_H_
#define GPIO_H_
#include "xil_types.h"

typedef enum {
    BUILTIN_10M = 0,
    GPS_10M     = 1,
    EXT_10M     = 2,
    INVALID     = 3
} ClockSource;

typedef enum{
    GPS_PPS = 0,
    EXT_PPS = 1
}PpsSource;

void set_pps_sel(PpsSource);
void set_clk_sel(ClockSource s);
void set_bit_shift(uint32_t s);

#endif /* GPIO_H_ */
