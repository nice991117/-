#ifndef __FLASH_H
#define __FLASH_H
#include "main.h"

#define FLASH_USER_START_ADDR     0x08004000

extern uint32_t DATA[6];

void flash_test(void);

#endif
