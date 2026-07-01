#include "gun.h"
#include <stdlib.h>

extern TIM_HandleTypeDef htim12;


void DC_Motor_SetSpeed(int8_t speed)
{
    if (speed > 100)  speed = 100;
    if (speed < -100) speed = -100;

    uint32_t pwm = (uint32_t)((abs(speed) * 49) / 100);

    if (speed > 0)
    {
        __HAL_TIM_SET_COMPARE(&htim12, TIM_CHANNEL_1, pwm);
        __HAL_TIM_SET_COMPARE(&htim12, TIM_CHANNEL_2, 0);
    }
    else if (speed < 0)
    {
        __HAL_TIM_SET_COMPARE(&htim12, TIM_CHANNEL_1, 0);
        __HAL_TIM_SET_COMPARE(&htim12, TIM_CHANNEL_2, pwm);
    }
    else
    {
        __HAL_TIM_SET_COMPARE(&htim12, TIM_CHANNEL_1, 0);
        __HAL_TIM_SET_COMPARE(&htim12, TIM_CHANNEL_2, 0);
    }
}

