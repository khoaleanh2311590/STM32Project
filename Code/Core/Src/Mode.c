/*
 * Mode.c
 *
 *  Created on: 23 thg 10, 2025
 *      Author: acer
 */
#include "Mode.h"
#include "i2c-lcd.h"
int INIT_RED;
int INIT_GREEN;
int INIT_YELLOW;
int Display_Red;
int Display_Green;
int Display_Yellow;
void fsm_Mode_Run(){
	switch(mode){
	case INIT_MODE:
		lcd_send_mode("Traffic");
		mode = TRAFFIC_MODE;
		break;
	case TRAFFIC_MODE:
		fsm_traffic_run_1();
		fsm_traffic_run_2();
		if(isButtonPressed(0)==1){
			mode=RED_MODE;
			setTimer(3,250);
			setTimer(5,250);
			lcd_send_mode("Red Setup");
			clearAllLed();
			Display_Red=defaultRED;
		}
		if(isButtonPressed(1)==1){
			mode=TRAFFIC_JAM;
			phase=RED_GREEN;
			setTimer(7, 250);
			clearAllLed();
		}
		break;
	case RED_MODE:
		if(isTimerExpired(3)==1){
			LedRedBlinky();
			setTimer(3, 250);
		}
		IncreaseCounter(&defaultRED,&Display_Red);
		if(isTimerExpired(5)==1){
		    lcd_send_7seg(Display_Red/1000);
			setTimer(5,250);
		}
		if(isButtonPressed(0)==1)
		{
			mode=YELLOW_MODE;
			lcd_send_mode("Yellow Setup");
			setTimer(3, 250);
			setTimer(5,250);
			clearAllLed();
			Display_Yellow=defaultYELLOW;
		}
		break;
	case YELLOW_MODE:
		if(isTimerExpired(3)==1){
			LedYellowBlinky();
			setTimer(3, 250);
		}
		IncreaseCounter(&defaultYELLOW,&Display_Yellow);
		if(isTimerExpired(5)==1){
			lcd_send_7seg(Display_Yellow/1000);
			setTimer(5,250);
		}
		if(isButtonPressed(0)==1)
		{
			mode=GREEN_MODE;
			setTimer(3, 250);
			setTimer(5,250);
			clearAllLed();
			Display_Green=defaultGREEN;
		}
		break;
	case GREEN_MODE:
		if(isTimerExpired(3)==1){
			LedGreenBlinky();
			setTimer(3, 250);
		}
		IncreaseCounter(&defaultGREEN, &Display_Green);
		if(isTimerExpired(5)==1){
			lcd_send_7seg(Display_Green/1000);
			setTimer(5,250);
		}
		if(isButtonPressed(0)==1)
		{
			mode=TRAFFIC_MODE;
			setTimer(3, 250);
			status1=INIT;
			status2=INIT;
		}
		break;

	case TRAFFIC_JAM:
		Traffic_Jam_FSM();
		if(isButtonPressed(0)==1){
			mode=TRAFFIC_MODE;
			clearAllLed();
			setTimer(3, 250);
			status1=INIT;
			status2=INIT;
		}
		break;
	}
}







