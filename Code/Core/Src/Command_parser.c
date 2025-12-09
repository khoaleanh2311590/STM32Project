/*
 * Command parser.c
 *
 *  Created on: 23 thg 11, 2025
 *      Author: acer
 */
#include <Command_parser.h>
uint8_t letter_index=0;
char letter_data[MAX_BUFFER_SIZE];
void command_parser_fsm (char kytu){
	if(kytu == '!') letter_index=0;
	if(letter_index < MAX_BUFFER_SIZE-1)
	{
		letter_data[letter_index]=kytu;
		letter_index++;
	}
	if(kytu =='#'){
		letter_data[letter_index]='\0';
		buffer_flag=1;
		letter_index=0;
	}


}

