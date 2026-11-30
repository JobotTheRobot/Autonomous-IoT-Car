/*
 * Display.c
 *
 *  Created on: Feb 5, 2026
 *      Author: jobot
 */

#include "functions.h"
#include "msp430.h"
#include "macros.h"
#include "LCD.h"

void Display_Process(void){
  if(update_display){
    update_display = 0;
    if(display_changed){
      display_changed = 0;
      Display_Update(0,0,0,0);
    }
  }
}

