#include "gun.h"
#include "husky.h"
#include "servo.h"
#include <string.h>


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

void shootface(void)
{
    HuskyBlock block;
    static uint8_t pos = 90;
    static uint8_t cntr_dtct = 0;
    static uint8_t cntr_ndtct = 0;

    if (getx(&block))
    {
    	cntr_dtct ++;
    	set_pos(2, 140);
    	set_pos(6, 50);
        if (block.xCenter < 140)
        {
            if (pos <= 170)
            {
                pos += 10;
            }
            set_pos(19, pos);
        }
        else if (block.xCenter > 180)
        {
            if (pos >= 10)
            {
                pos -= 10;
            }
            set_pos(19, pos);
        }
        else
        {
            set_pos(19, pos);
        }
        if (cntr_dtct>5){
        	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_3, GPIO_PIN_SET);
        }
    }
    else
    {
        cntr_ndtct++;
		if (cntr_ndtct>200){
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_3, GPIO_PIN_RESET);
			cntr_dtct = 0;
            cntr_ndtct = 0;
            set_pos(19, 90);
            set_pos(6, 40);
            set_pos(2, 40);
			}
    }
}

