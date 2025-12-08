#include "button.h"
int KeyReg0[NUM_OF_BUTTONS] = {NORMAL_STATE};
int KeyReg1[NUM_OF_BUTTONS] = {NORMAL_STATE};
int KeyReg2[NUM_OF_BUTTONS] = {NORMAL_STATE};
int KeyReg3[NUM_OF_BUTTONS] = {NORMAL_STATE};

int TimeOutForKeyPress[NUM_OF_BUTTONS] = {500,500,500};
int button_pressed[NUM_OF_BUTTONS] = {0};
int button_long_pressed[NUM_OF_BUTTONS] = {0};
int button_flag[NUM_OF_BUTTONS] = {0};
GPIO_TypeDef* ButtonPort[NUM_OF_BUTTONS] = {BUTTON_1_GPIO_Port, BUTTON_2_GPIO_Port, BUTTON_3_GPIO_Port, BUTTON_4_GPIO_Port};
uint16_t ButtonPin[NUM_OF_BUTTONS] = {BUTTON_1_Pin, BUTTON_2_Pin, BUTTON_3_Pin, BUTTON_4_Pin};

int isButtonPressed(int index){
	if(button_flag[index] == 1){
		button_flag[index] = 0;
		return 1;
	}
	return 0;
}

int isButtonLongPressed(int index){
	if(button_long_pressed[index] == 1){
		button_long_pressed[index] = 0;
		return 1;
	}
	return 0;
}
void getKeyInput(){
		for (int i = 0; i < NUM_OF_BUTTONS; i++){
			KeyReg2[i] = KeyReg1[i];
			KeyReg1[i] = KeyReg0[i];
			KeyReg0[i] = HAL_GPIO_ReadPin(ButtonPort[i], ButtonPin[i]);

			if ((KeyReg1[i] == KeyReg0[i]) && (KeyReg1[i] == KeyReg2[i])){
				if (KeyReg2[i] != KeyReg3[i]){
					KeyReg3[i] = KeyReg2[i];

					if (KeyReg3[i] == PRESSED_STATE){
						TimeOutForKeyPress[i] = 500;
						button_flag[i] = 1;
					}
				} else {
					TimeOutForKeyPress[i]--;
					if (TimeOutForKeyPress[i] == 0){
						TimeOutForKeyPress[i] = 500;
						if (KeyReg3[i] == PRESSED_STATE){
							button_long_pressed[i] = 1;
						}
					}
				}
			}
		}
	}
