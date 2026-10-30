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
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_3, GPIO_PIN_SET);
	HAL_Delay(1500);
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_3, GPIO_PIN_RESET);
	HAL_Delay(500);
}
