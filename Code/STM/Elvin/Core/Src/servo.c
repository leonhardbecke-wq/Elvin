#include "servo.h"


extern TIM_HandleTypeDef htim1;
extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim4;
extern TIM_HandleTypeDef htim5;
extern TIM_HandleTypeDef htim8;
extern TIM_HandleTypeDef htim9;

typedef struct
{
    TIM_HandleTypeDef *htim;
    uint32_t channel;
} ServoMap_t;

ServoMap_t servo_map[19] =
{
    {&htim1, TIM_CHANNEL_1}, // Motor 1
    {&htim1, TIM_CHANNEL_2}, // Motor 2
    {&htim1, TIM_CHANNEL_3}, // Motor 3
    {&htim1, TIM_CHANNEL_4}, // Motor 4

    {&htim2, TIM_CHANNEL_1}, // Motor 5
    {&htim2, TIM_CHANNEL_2}, // Motor 6
    {&htim2, TIM_CHANNEL_3}, // Motor 7
    {&htim2, TIM_CHANNEL_4}, // Motor 8

    {&htim3, TIM_CHANNEL_1}, // Motor 9
    {&htim3, TIM_CHANNEL_2}, // Motor 10
    {&htim3, TIM_CHANNEL_3}, // Motor 11
    {&htim3, TIM_CHANNEL_4}, // Motor 12

    {&htim4, TIM_CHANNEL_2}, // Motor 13
    {&htim4, TIM_CHANNEL_3}, // Motor 14

    {&htim5, TIM_CHANNEL_4}, // Motor 15

    {&htim8, TIM_CHANNEL_1}, // Motor 16
    {&htim8, TIM_CHANNEL_3}, // Motor 17
    {&htim8, TIM_CHANNEL_4}, // Motor 18

    {&htim9, TIM_CHANNEL_1}  // Motor 19
};

void Set_Servo_Angle (TIM_HandleTypeDef *htim, uint32_t channel, uint8_t angle){
	//Map angle (0-180) to pulse width (40-180 counts)
	uint32_t pulse_length = 40 + (angle*(180-40)/180);
	__HAL_TIM_SET_COMPARE(htim, channel, pulse_length);
}

void Motor_test(TIM_HandleTypeDef *htim, uint32_t channel,
                uint8_t angle_1, uint8_t angle_2, uint8_t inkrement)
// Führt eine Hin- und Herbewegung aus:
// Erst von angle_1 → angle_2, dann zurück von angle_2 → angle_1
{
    uint8_t angle = 0;

    for(angle = angle_1; angle <= angle_2; angle += inkrement){
        Set_Servo_Angle(htim, channel, angle);
        HAL_Delay(100);
    }

    for(angle = angle_2; angle >= angle_1; angle -= inkrement){
        Set_Servo_Angle(htim, channel, angle);
        HAL_Delay(100);
    }
}

void Motor_test_inv(TIM_HandleTypeDef *htim, uint32_t channel,
                uint8_t angle_1, uint8_t angle_2, uint8_t inkrement)
// Führt ebenfalls eine Hin- und Herbewegung aus,
// aber beginnt in der entgegengesetzten Richtung:
// Erst von angle_2 → angle_1, dann zurück von angle_1 → angle_2
{
    uint8_t angle = 0;

    for(angle = angle_2; angle >= angle_1; angle -= inkrement){
        Set_Servo_Angle(htim, channel, angle);
        HAL_Delay(100);
    }
    for(angle = angle_1; angle <= angle_2; angle += inkrement){
        Set_Servo_Angle(htim, channel, angle);
        HAL_Delay(100);
    }
}

void move(TIM_HandleTypeDef *htim, uint32_t channel,
          uint8_t angle_1, uint8_t angle_2, uint8_t inkrement)
// Führt eine EINWEG-Bewegung aus (keine Rückkehr):
// Die Richtung wird automatisch bestimmt:
// - Wenn angle_1 < angle_2 → aufsteigend
// - Wenn angle_1 > angle_2 → absteigend
{
    uint8_t angle;

    if(angle_1 <= angle_2)
    {
        for(angle = angle_1; angle <= angle_2; angle += inkrement)
        {
            Set_Servo_Angle(htim, channel, angle);
            HAL_Delay(100);
        }
    }
    else
    {
        for(angle = angle_1; angle >= angle_2; angle -= inkrement)
        {
            Set_Servo_Angle(htim, channel, angle);
            HAL_Delay(100);
        }
    }
}

void motortest_all (uint8_t motornumber){
	switch (motornumber){
		case 0: //all Motors

			move(&htim9, TIM_CHANNEL_1, 96, 40, 5);
			Motor_test(&htim9,TIM_CHANNEL_1 , 40, 140, 5);
			move(&htim9, TIM_CHANNEL_1, 40, 96, 5);

			//Motor 1
			Motor_test(&htim1, TIM_CHANNEL_1, 80, 100, 5);

			//Motor 2
			Motor_test_inv(&htim1, TIM_CHANNEL_2, 100, 120, 5);

			//Motor 3
			Motor_test(&htim1, TIM_CHANNEL_3, 80, 100, 5);

			//Motor 4
			Motor_test_inv(&htim1, TIM_CHANNEL_4, 80, 100, 5);

			//Motor 5
			Motor_test(&htim2, TIM_CHANNEL_1, 100, 120, 5);

			//Motor 6
			Motor_test_inv(&htim2, TIM_CHANNEL_2, 80, 100, 5);

			/* Stand
			//Motor 7
			Motor_test(&htim2, TIM_CHANNEL_3, 85, 92, 2);

			//Motor 8
			Motor_test_inv(&htim2, TIM_CHANNEL_4, 88, 95, 2);

			//Motor 9
			Motor_test(&htim3, TIM_CHANNEL_1, 85, 92, 2);

			//Motor 10
			Motor_test_inv(&htim3, TIM_CHANNEL_2, 88, 95, 2);
			 */

			//Motor 11
			Motor_test(&htim3, TIM_CHANNEL_3, 40, 60, 5);

			//Motor 12
			Motor_test(&htim3, TIM_CHANNEL_4, 40, 60, 5);

			//Motor 13
			Motor_test(&htim4, TIM_CHANNEL_2, 30, 40, 5);

			//Motor 14
			Motor_test(&htim4, TIM_CHANNEL_3, 170, 180, 5);

			//Motor 15
			Motor_test(&htim5, TIM_CHANNEL_4, 40, 60, 5);

			//Motor 16
			Motor_test(&htim8, TIM_CHANNEL_1, 160, 180, 5);

			//Motor 17
			Motor_test(&htim8, TIM_CHANNEL_3, 90, 110, 5);

			//Motor 18
			Motor_test_inv(&htim8, TIM_CHANNEL_4, 90, 110, 5);
			break;
		case 1:
			//Motor 1
			Motor_test(&htim1, TIM_CHANNEL_1, 80, 100, 5);
			break;
		case 2:
			//Motor 2
			Motor_test_inv(&htim1, TIM_CHANNEL_2, 100, 120, 5);
			break;
		case 3:
			//Motor 3
			Motor_test(&htim1, TIM_CHANNEL_3, 80, 100, 5);
			break;
		case 4:
			//Motor 4
			Motor_test_inv(&htim1, TIM_CHANNEL_4, 80, 100, 5);
			break;
		case 5:
			//Motor 5
			Motor_test(&htim2, TIM_CHANNEL_1, 100, 120, 5);
			break;
		case 6:
			//Motor 6
			Motor_test_inv(&htim2, TIM_CHANNEL_2, 80, 100, 5);
			break;
		case 7:
			//Motor 7
			Motor_test(&htim2, TIM_CHANNEL_3, 85, 92, 2);
			break;
		case 8:
			//Motor 8
			Motor_test_inv(&htim2, TIM_CHANNEL_4, 88, 95, 2);
			break;
		case 9:
			//Motor 9
			Motor_test(&htim3, TIM_CHANNEL_1, 85, 92, 2);
			break;
		case 10:
			//Motor 10
			Motor_test_inv(&htim3, TIM_CHANNEL_2, 88, 95, 2);
			break;
		case 11:
			//Motor 11
			Motor_test(&htim3, TIM_CHANNEL_3, 40, 60, 5);
			break;
		case 12:
			//Motor 12
			Motor_test(&htim3, TIM_CHANNEL_4, 40, 60, 5);
			break;
		case 13:
			//Motor 13
			Motor_test(&htim4, TIM_CHANNEL_2, 30, 40, 5);
			break;
		case 14:
			//Motor 14
			Motor_test(&htim4, TIM_CHANNEL_3, 170, 180, 5);
			break;
		case 15:
			//Motor 15
			Motor_test(&htim5, TIM_CHANNEL_4, 40, 60, 5);
			break;
		case 16:
			//Motor 16
			Motor_test(&htim8, TIM_CHANNEL_1, 160, 180, 5);
			break;
		case 17:
			//Motor 17
			Motor_test(&htim8, TIM_CHANNEL_3, 90, 110, 5);
			break;
		case 18:
			//Motor 18
			Motor_test_inv(&htim8, TIM_CHANNEL_4, 90, 110, 5);
			break;
		case 19:
			//Motor 19
			Motor_test(&htim9,TIM_CHANNEL_1 , 40, 140, 5);
			break;
	}
}



void set_pos(uint8_t motor_id, uint8_t angle)
	{
	    if (motor_id < 1 || motor_id > 19)
	        return;

	    if (angle > 180)
	        angle = 180;

	    uint32_t pulse_length = 40 + (angle * (180 - 40) / 180);

	    __HAL_TIM_SET_COMPARE(
	        servo_map[motor_id - 1].htim,
	        servo_map[motor_id - 1].channel,
	        pulse_length
	    );
        HAL_Delay(200);
	}

void set_pos_slow(uint8_t motor_id, uint8_t angl_strt, uint8_t angl_stop, uint8_t angl_incrmt, uint8_t timestep) {

	if (angl_incrmt == 0 || ((angl_stop - angl_strt) % angl_incrmt != 0)) {
		Error_Handler();
		return;
	}

	uint8_t position = angl_strt;
	set_pos(motor_id, position);
	HAL_Delay(timestep);

	while (position != angl_stop) {
		if (position < angl_stop) {
			position += angl_incrmt;
		} else {
			position -= angl_incrmt;
		}
		set_pos(motor_id, position);
		HAL_Delay(timestep);
	}
}

void set_pos_slow_parallel(uint8_t motor_id[],
                           uint8_t angl_strt[],
                           uint8_t angl_stop[],
                           uint8_t angl_incrmt,
                           uint8_t timestep) {

	uint8_t position[4];

	for (uint8_t i = 0; i < 4; i++) {
		if (angl_incrmt == 0 || ((angl_stop[i] - angl_strt[i]) % angl_incrmt != 0)) {
			Error_Handler();
			return;
		}
		position[i] = angl_strt[i];
		set_pos(motor_id[i], position[i]);
	}

	HAL_Delay(timestep);

	uint8_t done = 0;
	while (!done) {
		done = 1;

		for (uint8_t i = 0; i < 4; i++) {
			if (position[i] < angl_stop[i]) {
				position[i] += angl_incrmt;
				set_pos(motor_id[i], position[i]);
				done = 0;
			} else if (position[i] > angl_stop[i]) {
				position[i] -= angl_incrmt;
				set_pos(motor_id[i], position[i]);
				done = 0;
			}
		}

		if (!done) {
			HAL_Delay(timestep);
		}
	}
}



