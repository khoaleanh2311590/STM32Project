/*
 * fsm_traffic.c
 *
 *  Created on: Oct 23, 2025
 *      Author: acer
 */
#include "fsm_traffic.h"
#include "i2c-lcd.h"
int defaultRED = 5000;
int defaultGREEN = 3000;
int defaultYELLOW = 2000;
int counterRED1;
int counterGREEN1;
int counterYELLOW1;
int counterRED2;
int counterGREEN2;
int counterYELLOW2;
void fsm_traffic_run_1(){
	switch(status1){
	case INIT:
		status1 = AUTO_RED;
		counterRED1=defaultRED/1000;
		setTimer(2,1000);
		setTimer(6, 250);
		break;
	case AUTO_RED:
		red1_on();
		if(isTimerExpired(6)==1){
			lcd_send_7seg(counterRED1);
			setTimer(6, 250);
		}
		if(isTimerExpired(2)==1)
		{
			counterRED1--;

			setTimer(2,1000);
		}
		if (counterRED1==0){
			status1 = AUTO_GREEN;
			counterGREEN1=defaultGREEN/1000;
			setTimer(2, 1000);
			setTimer(6, 250);
		}
		break;
	case AUTO_GREEN:
		green1_on();
		if(isTimerExpired(6)==1){
			lcd_send_7seg(counterGREEN1);
			setTimer(6, 250);
		}
		if(isTimerExpired(2)==1)
		{
			counterGREEN1--;
			lcd_send_7seg(counterGREEN1);
			setTimer(2,1000);
		}
		if (counterGREEN1==0){
			status1 = AUTO_YELLOW;
			counterYELLOW1=defaultYELLOW/1000;
			setTimer(2, 1000);
			setTimer(6, 250);
		}
		break;
	case AUTO_YELLOW:
		yellow1_on();
		if(isTimerExpired(6)==1){
			lcd_send_7seg(counterYELLOW1);
			setTimer(6, 250);
		}
		if(isTimerExpired(2)==1)
		{
			counterYELLOW1--;
			lcd_send_7seg(counterYELLOW1);
			setTimer(2,1000);
		}
		if (counterYELLOW1==0){
			status1 = AUTO_RED;
			counterRED1=defaultRED/1000;
			setTimer(2, 1000);
			setTimer(6, 250);
		}
		break;
	default:
		break;
	}
}
void fsm_traffic_run_2(){
	switch(status2){
	case INIT:
		status2 = AUTO_GREEN;
		counterGREEN2=defaultGREEN/1000;
		setTimer(4,1000);

		break;
	case AUTO_RED:
		red2_on();
		if(isTimerExpired(4)==1)
		{
			counterRED2--;
			setTimer(4,1000);
		}
		if (counterRED2==0){
			status2 = AUTO_GREEN;
			counterGREEN2=defaultGREEN/1000;
			setTimer(4, 1000);
		}
		break;
	case AUTO_GREEN:
		green2_on();
		if(isTimerExpired(4)==1)
		{
			counterGREEN2--;
			setTimer(4,1000);
		}
		if (counterGREEN2==0){
			status2 = AUTO_YELLOW;
			counterYELLOW2=defaultYELLOW/1000;
			setTimer(4, 1000);
		}
		break;
	case AUTO_YELLOW:
		yellow2_on();
		if(isTimerExpired(4)==1)
		{
			counterYELLOW2--;
			setTimer(4,1000);
		}
		if (counterYELLOW2==0){
			status2 = AUTO_RED;
			counterRED2=defaultRED/1000;
			setTimer(4, 1000);
		}
		break;
	default:
		break;
	}
}

