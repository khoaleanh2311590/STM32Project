#include "main.h"
#include "uart_communication.h"
#include <string.h>
#include <stdio.h>
#define MAX_BUFFER_SIZE 30
extern uint8_t letter_index;

extern char letter_data[MAX_BUFFER_SIZE];
void command_parser_fsm (char kytu);

