#include "moves.h"
#include "servo.h"


void walk (void){
	init_pos();
	HAL_Delay(500);
	set_pos_slow(4,50,80,10,20);

	//step1:
	uint8_t motors[4] = {9,10,17,18};
	uint8_t start[4] = {90,90,105,105};
	uint8_t stop[4] = {130,135,130,130};

	set_pos_slow_parallel(motors,start,stop,5,5);
}

void init_pos(void){
    // Motor 19
	set_pos(19,96);
    // Motor 1
	set_pos(1,170);
    // Motor 2
	set_pos(2,40);
    // Motor 3
	set_pos(3,150);
    // Motor 4
	set_pos(4,50);
    // Motor 5
	set_pos(5,180);
    // Motor 6
	set_pos(6,40);
    // Motor 7
	set_pos(7,80);
    // Motor 8
	set_pos(8,90);
    // Motor 9
	set_pos(9,90);
    // Motor 10
	set_pos(10,90);
    // Motor 11
	set_pos(11,40);
    // Motor 12
	set_pos(12,40);
    // Motor 13
	set_pos(13,35);
    // Motor 14
	set_pos(14,160);
    // Motor 15
	set_pos(15,40);
    // Motor 16
	set_pos(16,165);
    // Motor 17
	set_pos(17,105);
    // Motor 18
	set_pos(18,105);

}
