#ifndef INC_GUN_H_
#define INC_GUN_H_

#include "stm32f4xx_hal.h"
#include <stdlib.h>

void DC_Motor_SetPWM(uint8_t percent);

void shoot (void);
void shootface (void);

#endif /* INC_GUN_H_ */
