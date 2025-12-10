/*
 * fsm_traffic.h
 *
 *  Created on: Oct 23, 2025
 *      Author: acer
 */

#ifndef INC_FSM_TRAFFIC_H_
#define INC_FSM_TRAFFIC_H_
#include "global.h"
#include "software_timer.h"
extern int defaultRED;
extern int defaultGREEN;
extern int defaultYELLOW;
extern int counterRED1;
extern int counterRED2;
extern int counterYELLOW1;
extern int counterYELLOW2;
extern int counterGREEN1;
extern int counterGREEN2;
void fsm_traffic_run_1();
void fsm_traffic_run_2();

#endif /* INC_FSM_TRAFFIC_H_ */
