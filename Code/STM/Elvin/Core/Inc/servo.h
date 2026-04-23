#ifndef SERVO_H
#define SERVO_H

#include "stm32f4xx_hal.h"
#include "main.h"

void move(TIM_HandleTypeDef *htim, uint32_t channel,
          uint8_t angle_1, uint8_t angle_2, uint8_t inkrement);

void Motor_test(TIM_HandleTypeDef *htim, uint32_t channel,
                uint8_t angle_1, uint8_t angle_2, uint8_t inkrement);

void Motor_test_inv(TIM_HandleTypeDef *htim, uint32_t channel,
                    uint8_t angle_1, uint8_t angle_2, uint8_t inkrement);

void motortest_all(uint8_t motornumber);

void set_pos(uint8_t motor_id, uint8_t angle);

void init_pos(void);

#endif
