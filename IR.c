/*
 * IR.c
 *
 *  Created on: Mar 3, 2026
 *      Author: jobot
 */

#include "macros.h"

void IR_Emitter_On(void){
    P2OUT |= IR_LED;

    display_line[0][0] = 'E';
    display_line[0][1] = ':';
    display_line[0][2] = ' ';
    display_line[0][3] = 'O';
    display_line[0][4] = 'N';
    display_line[0][5] = ' ';
    display_line[0][6] = ' ';
    display_line[0][7] = ' ';
    display_line[0][8] = ' ';
    display_line[0][9] = ' ';
    display_line[0][10] = '\0';

    display_changed = TRUE;
}

void IR_Emitter_Off(void){
    P2OUT &= ~IR_LED;

    display_line[0][0] = 'E';
    display_line[0][1] = ':';
    display_line[0][2] = ' ';
    display_line[0][3] = 'O';
    display_line[0][4] = 'F';
    display_line[0][5] = 'F';
    display_line[0][6] = ' ';
    display_line[0][7] = ' ';
    display_line[0][8] = ' ';
    display_line[0][9] = ' ';
    display_line[0][10] = '\0';

    display_changed = TRUE;
}

unsigned char IR_Emitter_State(void){
    if(P2OUT & IR_LED){
        return 1;
    } else {
        return 0;
    }
}
