/*
 * display.c
 *
 *  Created on: Dec 8, 2025
 *      Author: acer
 */
#include "display.h"
void clearAllLed(){
	HAL_GPIO_WritePin(Traffic_1_A_GPIO_Port, Traffic_1_A_Pin, RESET);
	HAL_GPIO_WritePin(Traffic_1_B_GPIO_Port, Traffic_1_B_Pin, RESET);
	HAL_GPIO_WritePin(Traffic_2_A_GPIO_Port, Traffic_2_A_Pin, RESET);
	HAL_GPIO_WritePin(Traffic_2_B_GPIO_Port, Traffic_2_B_Pin, RESET);
}
void red1_on(){
	HAL_GPIO_WritePin(Traffic_1_A_GPIO_Port, Traffic_1_A_Pin, SET);
	HAL_GPIO_WritePin(Traffic_1_B_GPIO_Port, Traffic_1_B_Pin, SET);
}
void yellow1_on(){
	HAL_GPIO_WritePin(Traffic_1_A_GPIO_Port, Traffic_1_A_Pin, RESET);
	HAL_GPIO_WritePin(Traffic_1_B_GPIO_Port, Traffic_1_B_Pin, SET);
}
void green1_on(){
	HAL_GPIO_WritePin(Traffic_1_A_GPIO_Port, Traffic_1_A_Pin, SET);
	HAL_GPIO_WritePin(Traffic_1_B_GPIO_Port, Traffic_1_B_Pin, RESET);
}
void red2_on(){
	HAL_GPIO_WritePin(Traffic_2_A_GPIO_Port, Traffic_2_A_Pin, SET);
	HAL_GPIO_WritePin(Traffic_2_B_GPIO_Port, Traffic_2_B_Pin, SET);
}
void yellow2_on(){
	HAL_GPIO_WritePin(Traffic_2_A_GPIO_Port, Traffic_2_A_Pin, RESET);
	HAL_GPIO_WritePin(Traffic_2_B_GPIO_Port, Traffic_2_B_Pin, SET);
}
void green2_on(){
	HAL_GPIO_WritePin(Traffic_2_A_GPIO_Port, Traffic_2_A_Pin, SET);
	HAL_GPIO_WritePin(Traffic_2_B_GPIO_Port, Traffic_2_B_Pin, RESET);
}
void LedRedBlinky(){
	HAL_GPIO_TogglePin(Traffic_1_A_GPIO_Port, Traffic_1_A_Pin);
	HAL_GPIO_TogglePin(Traffic_1_B_GPIO_Port, Traffic_1_B_Pin);
	HAL_GPIO_TogglePin(Traffic_2_A_GPIO_Port, Traffic_2_A_Pin);
	HAL_GPIO_TogglePin(Traffic_2_B_GPIO_Port, Traffic_2_B_Pin);
}
void LedYellowBlinky(){
	HAL_GPIO_WritePin(Traffic_1_A_GPIO_Port, Traffic_1_A_Pin, RESET);
	HAL_GPIO_TogglePin(Traffic_1_B_GPIO_Port, Traffic_1_B_Pin);
	HAL_GPIO_WritePin(Traffic_2_A_GPIO_Port, Traffic_2_A_Pin, RESET);
	HAL_GPIO_TogglePin(Traffic_2_B_GPIO_Port, Traffic_2_B_Pin);
}
void LedGreenBlinky(){
	HAL_GPIO_TogglePin(Traffic_1_A_GPIO_Port, Traffic_1_A_Pin);
	HAL_GPIO_WritePin(Traffic_1_B_GPIO_Port, Traffic_1_B_Pin, RESET);
	HAL_GPIO_TogglePin(Traffic_2_A_GPIO_Port, Traffic_2_A_Pin);
	HAL_GPIO_WritePin(Traffic_2_B_GPIO_Port, Traffic_2_B_Pin, RESET);
}
void red1_blinky(){
	HAL_GPIO_TogglePin(Traffic_1_A_GPIO_Port, Traffic_1_A_Pin);
	HAL_GPIO_TogglePin(Traffic_1_B_GPIO_Port, Traffic_1_B_Pin);
}
void red2_blinky(){
	HAL_GPIO_TogglePin(Traffic_2_A_GPIO_Port, Traffic_2_A_Pin);
	HAL_GPIO_TogglePin(Traffic_2_B_GPIO_Port, Traffic_2_B_Pin);
}
void yellow1_blinky(){
	HAL_GPIO_WritePin(Traffic_1_A_GPIO_Port, Traffic_1_A_Pin, RESET);
	HAL_GPIO_TogglePin(Traffic_1_B_GPIO_Port, Traffic_1_B_Pin);
}
void yellow2_blinky(){
	HAL_GPIO_WritePin(Traffic_2_A_GPIO_Port, Traffic_2_A_Pin, RESET);
	HAL_GPIO_TogglePin(Traffic_2_B_GPIO_Port, Traffic_2_B_Pin);
}
void green1_blinky(){
	HAL_GPIO_TogglePin(Traffic_1_A_GPIO_Port, Traffic_1_A_Pin);
	HAL_GPIO_WritePin(Traffic_1_B_GPIO_Port, Traffic_1_B_Pin, RESET);
}
void green2_blinky(){
	HAL_GPIO_TogglePin(Traffic_2_A_GPIO_Port, Traffic_2_A_Pin);
	HAL_GPIO_WritePin(Traffic_2_B_GPIO_Port, Traffic_2_B_Pin, RESET);
}
