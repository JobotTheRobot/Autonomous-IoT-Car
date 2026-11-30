/*
 * movement.c
 *
 *  Created on: Feb 18, 2026
 *      Author: jobot
 */

#include "macros.h"

extern volatile unsigned int motion_state = MOTION_FWD1;
extern volatile unsigned int motion_ticks = 0;

/*
void Motors_Stop() {
    P6OUT &= ~L_FORWARD; // Set Port pin Low [Wheel Off]
    P6OUT &= ~R_FORWARD; // Set Port pin Low [Wheel Off]
    P6OUT &= ~L_REVERSE; // Set Port pin Low [Wheel Off]
    P6OUT &= ~R_REVERSE; // Set Port pin Low [Wheel Off]
}

void Motors_Forward() {
    P6OUT &= ~L_REVERSE; // Set Port pin Low [Wheel Off]
    P6OUT &= ~R_REVERSE; // Set Port pin Low [Wheel Off]
    P6OUT |= L_FORWARD; // Set Port pin High [Wheel On]
    P6OUT |= R_FORWARD; // Set Port pin High [Wheel On]
}

void Motors_Reverse() {
    P6OUT &= ~L_FORWARD;
    P6OUT &= ~R_FORWARD;
    P6OUT |= L_REVERSE;
    P6OUT |= R_REVERSE;
}

void Motors_Spin_CW() {
    P6OUT &= ~L_FORWARD;
    P6OUT &= ~R_REVERSE;
    P6OUT |= R_FORWARD;
    P6OUT |= L_REVERSE;
}

void Motors_Spin_CCW() {
    P6OUT &= ~R_FORWARD;
    P6OUT &= ~L_REVERSE;
    P6OUT |= L_FORWARD;
    P6OUT |= R_REVERSE;
}
 */

void Motors_Stop(void) {
    LEFT_FORWARD_SPEED  = WHEEL_OFF;
    RIGHT_FORWARD_SPEED = WHEEL_OFF;
    LEFT_REVERSE_SPEED  = WHEEL_OFF;
    RIGHT_REVERSE_SPEED = WHEEL_OFF;
}


unsigned int SpeedToDuty(int speed){
    if(speed < 0) speed = -speed;

    if(speed >= 100) return 50000;
    if(speed >= 95)  return 47500;
    if(speed >= 90)  return 45000;
    if(speed >= 85)  return 42500;
    if(speed >= 80)  return 40000;
    if(speed >= 75)  return 37500;
    if(speed >= 70)  return 35000;
    if(speed >= 65)  return 32500;
    if(speed >= 60)  return 30000;
    if(speed >= 55)  return 27500;
    if(speed >= 50)  return 25000;
    if(speed >= 45)  return 22500;
    if(speed >= 40)  return 20000;
    if(speed >= 35)  return 17500;
    if(speed >= 30)  return 15000;
    if(speed >= 25)  return 12500;
    if(speed >= 20)  return 10000;
    if(speed >= 15)  return 7500;
    if(speed >= 10)  return 5000;
    if(speed >= 5)   return 2500;
    return 0;
}

void Motors_SetSpeed(int left, int right) {
    unsigned int left_duty;
    unsigned int right_duty;

    // limit command range to -100..100
    if (left > 100)  left = 100;
    if (left < -100) left = -100;
    if (right > 100)  right = 100;
    if (right < -100) right = -100;

    // convert percent command to PWM duty
    left_duty  = SpeedToDuty(left);
    right_duty = SpeedToDuty(right);

    // left motor
    if (left > 0) {
        LEFT_REVERSE_SPEED = WHEEL_OFF;
        LEFT_FORWARD_SPEED = left_duty;
    } else if (left < 0) {
        LEFT_FORWARD_SPEED = WHEEL_OFF;
        LEFT_REVERSE_SPEED = left_duty;
    } else {
        LEFT_FORWARD_SPEED = WHEEL_OFF;
        LEFT_REVERSE_SPEED = WHEEL_OFF;
    }

    // right motor
    if (right > 0) {
        RIGHT_REVERSE_SPEED = WHEEL_OFF;
        RIGHT_FORWARD_SPEED = right_duty;
    } else if (right < 0) {
        RIGHT_FORWARD_SPEED = WHEEL_OFF;
        RIGHT_REVERSE_SPEED = right_duty;
    } else {
        RIGHT_FORWARD_SPEED = WHEEL_OFF;
        RIGHT_REVERSE_SPEED = WHEEL_OFF;
    }
}

void Check_Motors(void) {
    if ((P6IN & L_FORWARD) && (P6IN & L_REVERSE)) {
        Motors_Stop();
        P1OUT |= RED_LED;
    }
    if ((P6IN & R_FORWARD) && (P6IN & R_REVERSE)) {
        Motors_Stop();
        P1OUT |= RED_LED;
    }
}


void Run_To_Line(void) {
    static unsigned char state = STATE_INIT;
    static unsigned int  t0 = 0;

    unsigned char left_on_black;
    unsigned char right_on_black;

    left_on_black  = (ADC_Left_Detect  > BLACK_THR_L);
    right_on_black = (ADC_Right_Detect > BLACK_THR_R);

    switch(state) {

    case STATE_INIT:
        Motors_Stop();
        IR_Emitter_On();

        strcpy(display_line[0], "WAITING   ");
        display_changed = TRUE;

        t0 = Time_Sequence;
        state = STATE_DELAY_START;
        break;

    case STATE_DELAY_START:
        Motors_Stop();

        strcpy(display_line[0], "WAITING   ");
        display_changed = TRUE;

        if ((unsigned int)(Time_Sequence - t0) >= 25) {   // 5.0 sec
            state = STATE_INTERCEPT;
        }
        break;

    case STATE_INTERCEPT:
        strcpy(display_line[0], "INTERCEPT ");
        display_changed = TRUE;

        Motors_SetSpeed(50, 50);

        if (left_on_black || right_on_black) {
            Motors_Stop();
            t0 = Time_Sequence;
            state = STATE_PAUSE_ON_LINE;
        }
        break;

    case STATE_PAUSE_ON_LINE:
        strcpy(display_line[0], "WAITING   ");
        display_changed = TRUE;

        Motors_Stop();

        if ((unsigned int)(Time_Sequence - t0) >= 20) {   // 4.0 sec
            state = STATE_ALIGN_ON_LINE;
        }
        break;

    case STATE_ALIGN_ON_LINE:
        strcpy(display_line[0], "TURNING   ");
        display_changed = TRUE;

        if (left_on_black && !right_on_black) {
            Motors_SetSpeed(40, -40);    // CW
        } else if (right_on_black && !left_on_black) {
            Motors_SetSpeed(-40, 40);    // CCW
        } else if (left_on_black && right_on_black) {
            Motors_Stop();
            t0 = Time_Sequence;
            state = STATE_READY_TO_FOLLOW;
        } else {
            Motors_SetSpeed(-40, 40);    // keep searching
        }
        break;

    case STATE_READY_TO_FOLLOW:
        strcpy(display_line[0], "CIRCLING  ");
        display_changed = TRUE;

        Motors_Stop();

        t0 = Time_Sequence;              // start timing the 2-lap circle travel
        state = STATE_CIRCLE_FOLLOW;
        break;

    case STATE_CIRCLE_FOLLOW:
        strcpy(display_line[0], "CIRCLING  ");
        display_changed = TRUE;

        Run_Line_Following();            // implemented separately

        if ((unsigned int)(Time_Sequence - t0) >= TWO_LAP_TIME) {
            Motors_Stop();
            t0 = Time_Sequence;
            state = STATE_EXIT_TO_CENTER;
        }
        break;

    case STATE_EXIT_TO_CENTER:
        strcpy(display_line[0], "TURN IN   ");
        display_changed = TRUE;

        Motors_SetSpeed(-30, 30);

        if ((unsigned int)(Time_Sequence - t0) >= 2) {  // 0.4 sec
            t0 = Time_Sequence;
            state = STATE_DRIVE_TO_CENTER;
        }
        break;

    case STATE_DRIVE_TO_CENTER:
        strcpy(display_line[0], "TO CENTER ");
        display_changed = TRUE;

        Motors_SetSpeed(50, 50);

        if ((unsigned int)(Time_Sequence - t0) >= 8) {    // 1.6 sec
            state = STATE_STOPPED;
        }
        break;

    case STATE_STOPPED:
    default:
        strcpy(display_line[0], "STOPPED   ");
        display_changed = TRUE;

        Motors_Stop();
        IR_Emitter_Off();
        break;
    }
}

void Run_Line_Following(void) {
    static unsigned char last_turn = 0;

    unsigned char left_on_black;
    unsigned char right_on_black;

    left_on_black  = (ADC_Left_Detect  > threshold_left);
    right_on_black = (ADC_Right_Detect > threshold_right);

    if (left_on_black && !right_on_black) {
        Motors_SetSpeed(80, 0);
        last_turn = 1;
    }
    else if (!left_on_black && right_on_black) {
        Motors_SetSpeed(0, 80);
        last_turn = 2;
    }
    else if (left_on_black && right_on_black) {
        Motors_SetSpeed(100, 100);
    }
    else {
        if (last_turn == 1) {
            Motors_SetSpeed(-40, 60);
        }
        else if (last_turn == 2) {
            Motors_SetSpeed(60, -40);
        }
        else {
            Motors_SetSpeed(-30, -30);
        }
    }

}

void Calibrate(void) {
    switch (calibration_state){
    case 0:
        IR_Emitter_On();
        DisplayMgr_SetCalibrationState(0);
        DisplayMgr_SetMode(DISPLAY_MODE_CALIBRATION);
        display_changed = TRUE;
        calibration_state = 1;
        break;
    case 1:
        white_val_left = ADC_Left_Detect;
        white_val_right = ADC_Right_Detect;

        DisplayMgr_SetCalibrationState(1);
        DisplayMgr_SetMode(DISPLAY_MODE_CALIBRATION);
        display_changed = TRUE;
        calibration_state = 2;
        break;
    case 2:
        black_val_left = ADC_Left_Detect;
        black_val_right = ADC_Right_Detect;

        threshold_left = black_val_left - (black_val_left - white_val_left)/3;
        threshold_right = black_val_right - (black_val_right - white_val_right)/3;

        DisplayMgr_SetCalibrationState(2);
        DisplayMgr_SetMode(DISPLAY_MODE_CALIBRATION);
        display_changed = TRUE;
        calibration_state = 3;
        break;
    default:
        break;
    }
}
