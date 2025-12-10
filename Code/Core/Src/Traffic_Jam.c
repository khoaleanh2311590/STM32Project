/*
 * Traffic_Jam.c
 *
 *  Created on: 8 thg 11, 2025
 *      Author: acer
 */
#include "Traffic_Jam.h"
#include "i2c-lcd.h"
void Traffic_Jam_FSM(){
switch(phase){
	case INIT_STOP:
		phase = RED_GREEN;
		setTimer(7, 25);
	case RED_GREEN:
		if(isTimerExpired(7)==1){
			lcd_send_mode("RED_GREEN");
			red1_blinky();
			green2_blinky();
			setTimer(7, 250);
		}
		if(isButtonPressed(1)==1){
			phase = RED_AMBER;
			clearAllLed();
			setTimer(8, 25);
		}
		break;
	case RED_AMBER:
		if(isTimerExpired(7)==1){
			lcd_send_mode("RED_AMBER");
			red1_blinky();
			yellow2_blinky();
			setTimer(7, 250);
		}
		if(isButtonPressed(1)==1){
			phase = GREEN_RED;
			clearAllLed();
			setTimer(7, 25);
		}
		break;
	case GREEN_RED:
		if(isTimerExpired(7)==1){
			lcd_send_mode("GREEN_RED");
			green1_blinky();
			red2_blinky();
			setTimer(7, 250);
		}
		if(isButtonPressed(1)==1){
			phase = AMBER_RED;
			clearAllLed();
			setTimer(7, 25);
		}
		break;
	case AMBER_RED:
		if(isTimerExpired(7)==1){
			lcd_send_mode("AMBER_RED");
			yellow1_blinky();
			red2_blinky();
			setTimer(7, 250);
		}
		if(isButtonPressed(1)==1){
			phase = RED_GREEN;
			clearAllLed();
			setTimer(7, 25);
		}
		break;
	}
}
