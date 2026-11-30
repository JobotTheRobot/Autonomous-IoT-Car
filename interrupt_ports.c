/*
 * interrupt_ports.c
 *
 *  Created on: Mar 5, 2026
 *      Author: jobot
 */

#include "macros.h"

// Port4 ISR: SW1 - disable pin IRQ during debounce, arm Timer B0 CCR1.
#pragma vector=PORT4_VECTOR
__interrupt void Port4_ISR(void){
    if(P4IFG & SW1){
        P4IFG &= ~SW1; // clear flag
        P4IE  &= ~SW1; // disable SW1 interrupt during debounce

        // strcpy(display_line[3], "Switch 1  ");
        switch_event = SW_1;
        display_changed = TRUE;

        debounce_count_sw1 = 0;
        debounce_active_sw1 = TRUE;

        TB0CCTL1 &= ~CCIFG;
        TB0CCTL1 |=  CCIE;  // enable CCR1 debounce interrupt

        TB0CCR1 = TB0R + TB0CCR0_INTERVAL;   // for SW1
    }
}

// Port2 ISR: SW2 - disable pin IRQ during debounce, arm Timer B0 CCR2.
#pragma vector=PORT2_VECTOR
__interrupt void Port2_ISR(void){
    if(P2IFG & SW2){
        P2IFG &= ~SW2;
        P2IE  &= ~SW2;

        // strcpy(display_line[3], "Switch 2  ");
        switch_event = SW_2;

        display_changed = TRUE;

        debounce_count_sw2 = 0;
        debounce_active_sw2 = TRUE;

        TB0CCTL2 &= ~CCIFG;
        TB0CCTL2 |=  CCIE;  // enable CCR2 debounce interrupt

        TB0CCR2 = TB0R + TB0CCR0_INTERVAL;   // for SW2
    }
}
