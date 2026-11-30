//------------------------------------------------------------------------------
// Main - foreground/background loop
//------------------------------------------------------------------------------

#include "macros.h"

void main(void){
    // WDTCTL = WDTPW | WDTHOLD;  // stop watchdog (optional)

    PM5CTL0 &= ~LOCKLPM5;

    Init_Ports();
    Init_ADC();
    Init_Clocks();
    Init_Conditions();
    Init_Timers();
    Init_DAC();
    Init_LCD();

    Motors_Stop();
    event = NONE;
    state = WAIT;

    wheel_move = 0;
    forward = TRUE;

    threshold_left = BLACK_THR_L;
    threshold_right = BLACK_THR_R;

    strcpy(display_line[0], "JOBOT JR. ");
    strcpy(display_line[1], "          ");
    strcpy(display_line[2], "          ");
    strcpy(display_line[3], "          ");
    display_changed = TRUE;
    DisplayMgr_Init();
    DisplayMgr_SetMode(DISPLAY_MODE_WAITING_INPUT);

    __enable_interrupt();

    // Serial / ESP32
    iot_boot_state = IOT_BOOT_STATE_IDLE;
    iot_boot_timer = 0;
    iot_configured = 0;
    iot_waiting_for_client = 1;

    Init_Serial(BAUD_115200);

    // Release ESP32 from reset
    P3OUT &= ~IOT_EN;
    P3OUT |=  IOT_EN;

    while(ALWAYS){
        if(Time_Sequence > 25 && !splash_done){
            splash_done = TRUE;
            // Serial_Display_Update();
            display_changed = TRUE;
        }

        IOT_Boot_StateMachine();
        IOT_Keepalive_Task();
        IOT_Process();
        IOT_Command_Execute_StateMachine();

        if(switch_event == SW_1){
            // Serial_Handle_SW1();
            switch_event = SW_NONE;
        } else if(switch_event == SW_2){
            // Serial_Handle_SW2();
            Calibrate();
            switch_event = SW_NONE;
        }

        DisplayMgr_Render();
        Display_Process();
        P3OUT ^= TEST_PROBE;

        Check_Motors();

        if(Last_Time_Sequence != Time_Sequence){
            Last_Time_Sequence = Time_Sequence;
            cycle_time++;
            time_change = 1;
        }
    }
}
