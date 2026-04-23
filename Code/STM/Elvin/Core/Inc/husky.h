#ifndef INC_HUSKY_H_
#define INC_HUSKY_H_

#include "stm32f4xx_hal.h"
#include "main.h"
#include <stdint.h>

typedef struct
{
    uint16_t xCenter;
    uint16_t yCenter;
    uint16_t width;
    uint16_t height;
    uint16_t id;
} HuskyBlock;

uint8_t getx(HuskyBlock *block);
uint8_t husky_knock(void);

#endif /* INC_HUSKY_H_ */
