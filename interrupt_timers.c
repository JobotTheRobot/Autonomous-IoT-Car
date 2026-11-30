/*
 * interrupt_timers.c
 *
 *  Created on: Mar 5, 2026
 *      Author: jobot
 */

#include "macros.h"

// TimerB0 CCR0 ISR

#pragma vector = TIMER0_B0_VECTOR
__interrupt void Timer0_B0_ISR(void){
    system_tick_count++;

    // Time_Sequence
    if(Time_Sequence++ > TIME_SEQUENCE_MAX){
        Time_Sequence = 0;
    }

    // update_display every 200ms
    if(display_count++ >= TWO_HUNDRED_MS_COUNT){
        display_count = 0;
        update_display = TRUE;
    }

    iot_wait++;
    TB0CCR0 += TB0CCR0_INTERVAL;
}

// TimerB0 CCR1/CCR2 ISR
// Used for switch debounce timing.
// CCR1 -> Switch 1 debounce
// CCR2 -> Switch 2 debounce
#pragma vector=TIMER0_B1_VECTOR
__interrupt void Timer0_B1_ISR(void){

    // CCR1 (SW1 debounce)
    if(TB0CCTL1 & CCIFG){
        TB0CCTL1 &= ~CCIFG;            // clear flag first
        TB0CCR1  += TB0CCR0_INTERVAL;  // schedule next 50ms tick

        if(debounce_active_sw1){
            debounce_count_sw1++;
            if(debounce_count_sw1 > DEBOUNCE_THRESHOLD){
                debounce_active_sw1 = FALSE;
                TB0CCTL1 &= ~CCIE;     // disable CCR1 interrupt
                P4IFG &= ~SW1;         // clear pending
                P4IE  |=  SW1;         // re-enable SW1 interrupt
            }
        }
    }

    // CCR2 (SW2 debounce)
    if(TB0CCTL2 & CCIFG){
        TB0CCTL2 &= ~CCIFG;
        TB0CCR2  += TB0CCR0_INTERVAL;

        if(debounce_active_sw2){
            debounce_count_sw2++;
            if(debounce_count_sw2 > DEBOUNCE_THRESHOLD){
                debounce_active_sw2 = FALSE;
                TB0CCTL2 &= ~CCIE;
                P2IFG &= ~SW2;
                P2IE  |=  SW2;
            }
        }
    }
}
