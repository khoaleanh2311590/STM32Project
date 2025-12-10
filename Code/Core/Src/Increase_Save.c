#include "Increase_Save.h"
#include "Mode.h"
#include "fsm_traffic.h"

int counterSave = 0;

void IncreaseCounter(int *num, int *display_value){
    if(isButtonPressed(1)==1){
        *display_value += 1000;
        if(*display_value > 99000) *display_value = 0;
    }
    if(isButtonPressed(2)==1){
        *num = *display_value;

        // Cập nhật ngay counter theo mode hiện tại
        switch(mode){
        case RED_MODE:
            counterRED1 = defaultRED / 1000;
            counterRED2 = defaultRED / 1000;
            break;
        case YELLOW_MODE:
            counterYELLOW1 = defaultYELLOW / 1000;
            counterYELLOW2 = defaultYELLOW / 1000;
            break;
        case GREEN_MODE:
            counterGREEN1 = defaultGREEN / 1000;
            counterGREEN2 = defaultGREEN / 1000;
            break;
        default:
            break;
        }
    }
}
