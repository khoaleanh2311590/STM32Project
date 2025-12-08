/*
 * trafficstatus.h
 *
 *  Created on: Oct 23, 2025
 *      Author: acer
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_
#define INIT		1
#define AUTO_RED	2
#define AUTO_GREEN	3
#define AUTO_YELLOW	4
#define INIT_MODE		10
#define TRAFFIC_MODE	11
#define RED_MODE		12
#define YELLOW_MODE		13
#define GREEN_MODE		14
#define TRAFFIC_JAM		15
#define INIT_STOP		20
#define RED_GREEN 		21
#define RED_AMBER		22
#define GREEN_RED		23
#define AMBER_RED		24
#include "main.h"
#include "software_timer.h"
#include "display.h"
#include "button.h"
extern int status1;
extern int status2;
extern int mode;
extern int phase;

#endif /* INC_GLOBAL_H_ */
