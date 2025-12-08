/*
 * Mode.h
 *
 *  Created on: 23 thg 10, 2025
 *      Author: acer
 */

#ifndef INC_MODE_H_
#define INC_MODE_H_
#include "main.h"
#include "fsm_traffic.h"
#include "display.h"
#include "Increase_Save.h"
#include "global.h"
#include "Traffic_Jam.h"
extern int INIT_RED;
extern int INIT_GREEN;
extern int INIT_YELLOW;
extern int Display_Red;
extern int Display_Green;
extern int Display_Yellow;
void fsm_Mode_Run();

#endif /* INC_MODE_H_ */
