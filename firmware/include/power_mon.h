#ifndef POWER_MON_H
#define POWER_MON_H

#include <stdint.h>

#define VCC_MIN_SAFE_MV 4500

void power_mon_init(void);

uint16_t power_mon_read_vcc_mv(void);


#endif