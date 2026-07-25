#include "gun.h"


extern TIM_HandleTypeDef htim12;


void DC_Motor_SetPWM(uint8_t percent)
{
    if (percent > 100)
    {
        percent = 100;
    }

    uint32_t compare = ((uint32_t)percent * 800U) / 100U;

    if (compare > 799U)
    {
        compare = 799U;
    }

    __HAL_TIM_SET_COMPARE(&htim12, TIM_CHANNEL_1, compare);
}

void shoot (void)
{
	DC_Motor_SetPWM(60); /* min 60 */
	HAL_Delay(1000);
	DC_Motor_SetPWM(0);
	HAL_Delay(500);
}
