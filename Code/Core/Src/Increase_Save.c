/*
 * Increase_Save.c
 *
 *  Created on: 23 thg 10, 2025
 *      Author: acer
 */
#include "Increase_Save.h"
int counterSave=0;
void IncreaseCounter(int *num, int *display_value){
	if(isButtonPressed(1)==1){
		*display_value+=1000;
		if(*display_value > 99000) *display_value = 0;
	}
	if(isButtonPressed(2)==1){
		*num=*display_value;
	}
}

