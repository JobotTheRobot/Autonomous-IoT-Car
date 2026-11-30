/*
 * ports.c
 *
 *  Created on: Feb 5, 2026
 *      Author: jobot
 */

#include "functions.h"
#include "msp430.h"
#include "macros.h"
#include "ports.h"

void Init_Port1(void){
    //------------------------------------------------------------------------------
    P1OUT = 0x00; // Initialize Port 1 outputs low
    P1DIR = 0x00; // Initialize Port 1 directions as input

    P1SEL0 &= ~RED_LED; // Configure RED_LED as GPIO
    P1SEL1 &= ~RED_LED;
    P1OUT &= ~RED_LED; // Start low (LED off)
    P1DIR |= RED_LED; // Set as output

    P1SEL0 |= A1_SEEED; // Configure A1_SEEED for peripheral function
    P1SEL1 |= A1_SEEED;
    P1OUT &= ~A1_SEEED; // Ensure low
    P1DIR &= ~A1_SEEED; // Set as input

    P1SEL0 |= V_DETECT_L; // Configure V_DETECT_L for peripheral function
    P1SEL1 |= V_DETECT_L;
    P1OUT &= ~V_DETECT_L; // Ensure low
    P1DIR &= ~V_DETECT_L; // Set as input

    P1SEL0 |= V_DETECT_R; // Configure V_DETECT_R for peripheral function
    P1SEL1 |= V_DETECT_R;
    P1OUT |= V_DETECT_R; // Enable pull-up
    P1DIR &= ~V_DETECT_R; // Set as input

    P1SEL0 |= A4_SEEED; // Configure A4_SEEED for peripheral function
    P1SEL1 |= A4_SEEED;
    P1OUT &= ~A4_SEEED; // Ensure low
    P1DIR &= ~A4_SEEED; // Set as input

    P1SEL0 |= V_THUMB; // Configure V_THUMB for peripheral function
    P1SEL1 |= V_THUMB;
    P1OUT |= V_THUMB; // Start high
    P1DIR |= V_THUMB; // Set as output

    P1SEL0 |=  UCA0RXD; // Select UART RX function
    P1SEL1 &= ~UCA0RXD;

    P1SEL0 |=  UCA0TXD; // Select UART TX function
    P1SEL1 &= ~UCA0TXD;
    //------------------------------------------------------------------------------
}

void Init_Port2(void){
    //------------------------------------------------------------------------------
    P2OUT = 0x00; // Initialize Port 2 outputs low
    P2DIR = 0x00; // Initialize Port 2 directions as input

    P2SEL0 &= ~SLOW_CLK; // Configure SLOW_CLK as GPIO
    P2SEL1 &= ~SLOW_CLK;
    P2OUT &= ~SLOW_CLK; // Start low
    P2DIR |= SLOW_CLK; // Set as output

    P2SEL0 &= ~CHECK_BAT; // Configure CHECK_BAT as GPIO
    P2SEL1 &= ~CHECK_BAT;
    P2OUT &= ~CHECK_BAT; // Start low
    P2DIR |= CHECK_BAT; // Set as output

    P2SEL0 &= ~IR_LED; // Configure IR_LED as GPIO
    P2SEL1 &= ~IR_LED;
    P2OUT &= ~IR_LED; // Start low
    P2DIR |= IR_LED; // Set as output

    P2SEL0 &= ~SW2; // Configure SW2 as GPIO input
    P2SEL1 &= ~SW2;
    P2OUT |= SW2; // Enable pull-up
    P2DIR &= ~SW2; // Set as input
    P2REN |= SW2; // Enable resistor

    // SW2 interrupt enable
    P2IES |=  SW2;   // falling edge (press) | for interrupts
    P2IFG &= ~SW2;   // clear pending
    P2IE  |=  SW2;   // enable

    P2SEL0 &= ~IOT_RUN_RED; // Configure IOT_RUN_RED as GPIO
    P2SEL1 &= ~IOT_RUN_RED;
    P2OUT &= ~IOT_RUN_RED; // Start low
    P2DIR |=  IOT_RUN_RED; // Set as output

    P2SEL0 &= ~DAC_ENB; // Configure DAC_ENB as GPIO
    P2SEL1 &= ~DAC_ENB;
    P2OUT |= DAC_ENB; // Start high
    P2DIR |= DAC_ENB; // Set as output

    P2SEL0 &= ~LFXOUT; // Select crystal function
    P2SEL1 |= LFXOUT;

    P2SEL0 &= ~LFXIN; // Select crystal function
    P2SEL1 |= LFXIN;
    //------------------------------------------------------------------------------
}

void Init_Port3(void){
    //------------------------------------------------------------------------------
    P3OUT = 0x00; // Initialize Port 3 outputs low
    P3DIR = 0x00; // Initialize Port 3 directions as input

    P3SEL0 &= ~TEST_PROBE; // Configure TEST_PROBE as GPIO
    P3SEL1 &= ~TEST_PROBE;
    P3OUT &= ~TEST_PROBE; // Ensure low
    P3DIR |=  TEST_PROBE; // Set as input (toggled by main)

    P3SEL0 |= OA2O; // Configure OA2O for analog output
    P3SEL1 |= OA2O;
    P3OUT &= ~OA2O; // Ensure low
    P3DIR &= ~OA2O; // Set as input

    P3SEL0 |= OA2N; // Configure OA2N for analog input
    P3SEL1 |= OA2N;
    P3OUT &= ~OA2N; // Ensure low
    P3DIR &= ~OA2N; // Set as input

    P3SEL0 |= OA2P; // Configure OA2P for analog input
    P3SEL1 |= OA2P;

    P3SEL0 |= SMCLK; // Output SMCLK
    P3SEL1 &= ~SMCLK;
    P3OUT &= ~SMCLK; // Start low
    P3DIR |= SMCLK; // Set as output

    P3SEL0 &= ~DAC_CNTL; // Configure DAC_CNTL as GPIO
    P3SEL1 &= ~DAC_CNTL;
    P3OUT &= ~DAC_CNTL; // Ensure low
    P3DIR &= ~DAC_CNTL; // Set as input

    P3SEL0 &= ~IOT_LINK_GRN; // Configure IOT_LINK_GRN as GPIO
    P3SEL1 &= ~IOT_LINK_GRN;
    P3OUT &= ~IOT_LINK_GRN; // Ensure low
    P3DIR |=  IOT_LINK_GRN; // Set as output

    P3SEL0 &= ~IOT_EN; // Configure IOT_EN as GPIO
    P3SEL1 &= ~IOT_EN;
    P3OUT &= ~IOT_EN; // Ensure low
    P3DIR |=  IOT_EN; // Set as output
    //------------------------------------------------------------------------------
}

void Init_Port4(void){
    //------------------------------------------------------------------------------
    P4OUT = 0x00; // Initialize Port 4 outputs low
    P4DIR = 0x00; // Initialize Port 4 directions as input

    P4SEL0 &= ~RESET_LCD; // Configure RESET_LCD as GPIO
    P4SEL1 &= ~RESET_LCD;
    P4OUT &= ~RESET_LCD; // Start low
    P4DIR |= RESET_LCD; // Set as output

    P4SEL0 &= ~SW1; // Configure SW1 as GPIO input
    P4SEL1 &= ~SW1;
    P4OUT |= SW1; // Enable pull-up
    P4DIR &= ~SW1; // Set as input
    P4REN |= SW1; // Enable resistor

    // SW1 interrupt enable
    P4IES |=  SW1;   // falling edge (press)
    P4IFG &= ~SW1;   // clear pending
    P4IE  |=  SW1;   // enable

    P4SEL0 |= UCA1TXD; // Select UART TX
    P4SEL1 &= ~UCA1TXD;

    P4SEL0 |= UCA1RXD; // Select UART RX
    P4SEL1 &= ~UCA1RXD;

    P4SEL0 &= ~UCB1_CS_LCD; // Configure chip select as GPIO
    P4SEL1 &= ~UCB1_CS_LCD;
    P4OUT |= UCB1_CS_LCD; // Set inactive high
    P4DIR |= UCB1_CS_LCD; // Set as output

    P4SEL0 |= UCB1CLK; // Select SPI clock
    P4SEL1 &= ~UCB1CLK;

    P4SEL0 |= UCB1SIMO; // Select SPI MOSI
    P4SEL1 &= ~UCB1SIMO;

    P4SEL0 |= UCB1SOMI; // Select SPI MISO
    P4SEL1 &= ~UCB1SOMI;
    //------------------------------------------------------------------------------
}

void Init_Port5(void){
    //------------------------------------------------------------------------------
    P5OUT = 0x00; // Initialize Port 5 outputs low
    P5DIR = 0x00; // Initialize Port 5 directions as input

    P5SEL0 &= ~V_BAT; // Configure V_BAT as GPIO input
    P5SEL1 &= ~V_BAT;
    P5OUT &= ~V_BAT;
    P5DIR &= ~V_BAT;

    P5SEL0 &= ~V_5_0; // Configure V_5_0 as GPIO input
    P5SEL1 &= ~V_5_0;
    P5OUT &= ~V_5_0;
    P5DIR &= ~V_5_0;

    P5SEL0 &= ~V_DAC; // Configure V_DAC as GPIO input
    P5SEL1 &= ~V_DAC;
    P5OUT &= ~V_DAC;
    P5DIR &= ~V_DAC;

    P5SEL0 &= ~V_3_3; // Configure V_3_3 as GPIO input
    P5SEL1 &= ~V_3_3;
    P5OUT &= ~V_3_3;
    P5DIR &= ~V_3_3;

    P5SEL0 &= ~IOT_BOOT; // Configure IOT_BOOT as GPIO input
    P5SEL1 &= ~IOT_BOOT;
    P5OUT |=  IOT_BOOT; // normal boot mode
    P5DIR |=  IOT_BOOT;
    //------------------------------------------------------------------------------
}

void Init_Port6(void){
    //------------------------------------------------------------------------------
    P6OUT = 0x00; // Initialize Port 6 outputs low
    P6DIR = 0x00; // Initialize Port 6 directions as input

    P6SEL0 |=  LCD_BACKLITE; // TimerB3.1 LCD backlight
    P6SEL1 &= ~LCD_BACKLITE;
    // P6OUT  &= ~LCD_BACKLITE; // Start high (backlight on)
    P6DIR  |=  LCD_BACKLITE; // Set as output

    P6SEL0 |=  R_FORWARD; // TimerB3.2 Right Forward
    P6SEL1 &= ~R_FORWARD;
    // P6OUT &= ~R_FORWARD;
    P6DIR |= R_FORWARD; // Set as output

    P6SEL0 |=  L_FORWARD; // TimerB3.3 Left Forward
    P6SEL1 &= ~L_FORWARD;
    // P6OUT &= ~L_FORWARD;
    P6DIR |= L_FORWARD; // Set as output

    P6SEL0 |=  R_REVERSE; // TimerB3.4 Right Reverse
    P6SEL1 &= ~R_REVERSE;
    // P6OUT &= ~R_REVERSE;
    P6DIR |= R_REVERSE; // Set as output

    P6SEL0 |=  L_REVERSE; // TimerB3.5 Left Reverse
    P6SEL1 &= ~L_REVERSE;
    // P6OUT &= ~L_REVERSE;
    P6DIR |= L_REVERSE; // Set as output

    P6SEL0 &= ~P6_5; // Configure P6_5 as GPIO
    P6SEL1 &= ~P6_5;
    P6OUT &= ~P6_5;
    P6DIR &= ~P6_5; // Set as input

    P6SEL0 &= ~GRN_LED; // Configure GRN_LED as GPIO
    P6SEL1 &= ~GRN_LED;
    P6OUT &= ~GRN_LED;
    P6DIR &= ~GRN_LED; // Set as input
    //------------------------------------------------------------------------------
}

void Init_Ports(void){
    Init_Port1();
    Init_Port2();
    Init_Port3();
    Init_Port4();
    Init_Port5();
    Init_Port6();
}
