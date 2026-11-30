/*
 * macros.h
 *
 *  Created on: Feb 5, 2026
 *      Author: jobot
 */


#ifndef MACROS_H_
#define MACROS_H_


#include "msp430.h"
#include <string.h>
#include <stdlib.h>
#include "functions.h"
#include "LCD.h"
#include "movement.h"
#include "ports.h"
#include "switches.h"
#include "ADC.h"
#include "IR.h"
#include "DAC.h"
#include "display_funcs.h"
#include "serial.h"
#include "iot.h"

#define ALWAYS                  (1)
#define RESET_STATE             (0)
#define RED_LED              (0x01) // RED LED 0
#define GRN_LED              (0x40) // GREEN LED 1
#define TEST_PROBE           (0x01) // 0 TEST PROBE
#define TRUE                 (0x01) //
#define FALSE                (0x00)


// STATES ======================================================================
#define NONE ('N')
#define STRAIGHT ('L')
#define CIRCLE ('C')
#define FIGURE8 ('F')
#define TRIANGLE ('T')
#define WAIT ('W')
#define START ('S')
#define RUN ('R')
#define END ('E')

#define MOTION_SEQ ('M')

#define WHEEL_COUNT_TIME_STRAIGHT (10)
#define RIGHT_COUNT_TIME_STRAIGHT (7)
#define LEFT_COUNT_TIME_STRAIGHT (8)
#define TRAVEL_DISTANCE_STRAIGHT (2)

#define WHEEL_COUNT_TIME_CIRCLE (20)
#define RIGHT_COUNT_TIME_CIRCLE (1)
#define LEFT_COUNT_TIME_CIRCLE (20)
#define TRAVEL_DISTANCE_CIRCLE (55)

#define WHEEL_COUNT_TIME_FIGURE8_0 (20)
#define RIGHT_COUNT_TIME_FIGURE8_0 (2)
#define LEFT_COUNT_TIME_FIGURE8_0 (20)
#define TRAVEL_DISTANCE_FIGURE8_0 (70)
#define WHEEL_COUNT_TIME_FIGURE8_1 (20)
#define RIGHT_COUNT_TIME_FIGURE8_1 (20)
#define LEFT_COUNT_TIME_FIGURE8_1 (2)
#define TRAVEL_DISTANCE_FIGURE8_1 (70)

#define WHEEL_COUNT_TIME_TRIANGLE_0 (20)
#define RIGHT_COUNT_TIME_TRIANGLE_0 (20)
#define LEFT_COUNT_TIME_TRIANGLE_0 (20)
#define TRAVEL_DISTANCE_TRIANGLE_0 (10)
#define WHEEL_COUNT_TIME_TRIANGLE_1 (20)
#define RIGHT_COUNT_TIME_TRIANGLE_1 (20)
#define LEFT_COUNT_TIME_TRIANGLE_1 (0)
#define TRAVEL_DISTANCE_TRIANGLE_1 (8)

#define WAITING2START (50)

#define PRESSED (0)
#define RELEASED (1)
#define OKAY (1)
#define NOT_OKAY (0)
#define DEBOUNCE_TIME (100)
#define DEBOUNCE_RESTART (0)

#define MOTION_FWD1      (0)
#define MOTION_PAUSE1    (1)
#define MOTION_REV2      (2)
#define MOTION_PAUSE2    (3)
#define MOTION_FWD3      (4)
#define MOTION_PAUSE3    (5)
#define MOTION_SPIN_CW   (6)
#define MOTION_PAUSE4    (7)
#define MOTION_SPIN_CCW  (8)
#define MOTION_PAUSE5    (9)
#define MOTION_DONE      (10)

// Interrupt
#define RESET_REGISTER         (0)

#define TB0CCR0_INTERVAL       (25000)  // 50ms: 8,000,000 / 2 / 8 / (1/0.050) = 25,000
#define FIFTY_MS_COUNT         (10)     // 10 * 50ms = 500ms backlight toggle rate
#define TWO_HUNDRED_MS_COUNT   (4)      // 4 * 50ms = 200ms display update rate

#define TIME_SEQUENCE_MAX      (250)

#define BACKLIGHT_TOGGLE_TICKS (4)      // 4*50ms = 200ms toggle

#define DEBOUNCE_THRESHOLD     (1)     // 20 * 50ms = 1000ms (within 800–1200ms)

#define SW_NONE  (0)
#define SW_1     (1)
#define SW_2     (2)

// Sensor stuff
// white:  L ~ 77   R ~155
// black:  L ~591   R ~659
#define BLACK_THR_L (400) //defaults
#define BLACK_THR_R (400)

//PWM
#define SLOW        (30000)
#define MEDIUM      (40000)
#define FAST        (50000)
#define BRIGHT      (50000)
#define DIM         (10000)

// States
#define STATE_INIT              (0)  // initial setup, turn on emitter
#define STATE_DELAY_START       (1)  // 5 sec delay before moving
#define STATE_INTERCEPT         (2)  // drive forward until line detected
#define STATE_PAUSE_ON_LINE     (3)  // stop 3–5 sec after detection
#define STATE_ALIGN_ON_LINE     (4)  // turn until both sensors on line

#define STATE_READY_TO_FOLLOW   (5)  // both sensors on line, ready to start following

#define STATE_CIRCLE_FOLLOW     (6)  // line following around circle
#define STATE_EXIT_TO_CENTER    (7)  // turn inward off circle
#define STATE_DRIVE_TO_CENTER   (8)  // short forward drive into center

#define STATE_STOPPED           (9) // final stopped state

#define TWO_LAP_TIME            (150)


// Serial BAUD
#define BEGINNING           (0)
#define SMALL_RING_SIZE     (64)
#define LARGE_RING_SIZE     (64)

#define BAUD_115200         (0)
#define BAUD_460800         (1)

#define UCA_BRW_115200      (4)
#define UCA_MCTLW_115200    (0x5551)

#define UCA_BRW_460800      (1)
#define UCA_MCTLW_460800    (0x4A11)

#define BAUD_9600           (2)
#define UCA_BRW_9600        (52)
#define UCA_MCTLW_9600      (0x4911)


// IOT State Machine
#define IOT_STATE_IDLE          (0)
#define IOT_STATE_SEND_CIPMUX   (1)
#define IOT_STATE_WAIT_CIPMUX   (2)
#define IOT_STATE_SEND_SERVER   (3)
#define IOT_STATE_WAIT_SERVER   (4)
#define IOT_STATE_SEND_CIFSR    (5)
#define IOT_STATE_WAIT_CIFSR    (6)
#define IOT_STATE_RUNNING       (7)
#define IOT_STATE_RESET_LOW     (8)
#define IOT_STATE_RESET_WAIT    (9)

// Timing constants (in Time_Sequence ticks, each tick = 50ms)
#define IOT_RESET_TICKS             (2)   // 100ms
#define IOT_BOOT_TICKS              (20)   // 1s
#define IOT_CMD_TICKS               (2)   // 100ms between commands
#define IOT_RESTORE_TICKS           (20)  // 1000ms for restore reboot
#define IOT_CWJAP_TICKS             (40)  // 2000ms for wifi connect

// IOT command config
#define IOT_PORT_NUMBER             "6004"
#define IOT_HOSTNAME                "JobotJr"
#define IOT_SECRET_PIN              "3141"
#define IOT_PIN_LENGTH              (4)
#define IOT_ENABLED                 (TRUE)


// Command system
#define CMD_START_CHAR      ('^')
#define CMD_TERMINATOR      (0x0D)
#define CMD_BUFFER_SIZE     (16)
#define IOT_CMD_BUFFER_SIZE (64)     // for AT commands sent to ESP32


// IOT Command Execution States
#define IOT_CMD_STATE_IDLE                  (0)
#define IOT_CMD_STATE_MOVING                (1)
#define IOT_CMD_STATE_CONT_FWD              (2)
#define IOT_CMD_STATE_DONE                  (3)
/* ^PINGdddd: continuous forward until ^PINSdddd stop command */
/* ^PINSdddd: stop any motion (duration digits ignored) */
/* ^PINEdddd: timed forward then stop (same speeds as F; dedicated client token) */
/* ^PINQdddd: autonomous black-line sequence (turn duration = dddd ticks) */
#define IOT_CMD_STATE_SEQ_BL_START          (4)
#define IOT_CMD_STATE_SEQ_BL_INTERCEPT      (5)
#define IOT_CMD_STATE_SEQ_PAUSE_INTERCEPT   (6)
#define IOT_CMD_STATE_SEQ_BL_TURN           (7)
#define IOT_CMD_STATE_SEQ_PAUSE_TURN        (8)
#define IOT_CMD_STATE_SEQ_BL_TRAVEL         (9)
#define IOT_CMD_STATE_SEQ_PAUSE_TRAVEL      (10)
#define IOT_CMD_STATE_SEQ_BL_CIRCLE         (11)
#define IOT_CMD_STATE_SEQ_PAUSE_CIRCLE      (12)
#define IOT_CMD_STATE_SEQ_BL_EXIT           (13)
#define IOT_CMD_STATE_SEQ_STOP              (14)

/* Time_Sequence: 5 steps per second (200 ms/step). 10 s = 50, 12 s = 60. */
#define IOT_Q_TA_PAUSE_TICKS     (60)   /* 12 s pause between events */
#define IOT_Q_TURN_TICKS         (3)    /* 0.6  s pause */
#define IOT_Q_TRAVEL_TICKS       (80)   /* 13s s BL Travel */
#define IOT_Q_CIRCLE_TICKS       (50)   /* 10 s BL Circle */
#define IOT_Q_EXIT_TICKS         (50)   /* 10 s BL Exit straight */


// Speed settings for IOT commands
#define IOT_SPEED_FWD_L         (60)
#define IOT_SPEED_FWD_R         (60)
#define IOT_SPEED_REV_L         (-60)
#define IOT_SPEED_REV_R         (-60)
#define IOT_SPEED_TURN_L_L      (25)
#define IOT_SPEED_TURN_L_R      (-25)
#define IOT_SPEED_TURN_R_L      (-25)
#define IOT_SPEED_TURN_R_R      (25)

#define IOT_SPEED_TURN_REV_L_L      (-50)
#define IOT_SPEED_TURN_REV_L_R      (0)
#define IOT_SPEED_TURN_REV_R_L      (0)
#define IOT_SPEED_TURN_REV_R_R      (-50)

#define IOT_SPEED_ARC_L_L         (60)
#define IOT_SPEED_ARC_L_R         (35)
#define IOT_SPEED_ARC_R_L         (35)
#define IOT_SPEED_ARC_R_R         (60)

// Boot states
#define IOT_BOOT_STATE_IDLE         (0)
#define IOT_BOOT_STATE_SET_MAC      (1)
#define IOT_BOOT_STATE_WAIT_MAC     (2)
#define IOT_BOOT_STATE_CWJAP        (3)
#define IOT_BOOT_STATE_WAIT_CWJAP   (4)
#define IOT_BOOT_STATE_CIPMUX       (5)
#define IOT_BOOT_STATE_WAIT_CIPMUX  (6)
#define IOT_BOOT_STATE_CIPSERVER    (7)
#define IOT_BOOT_STATE_WAIT_SERVER  (8)
#define IOT_BOOT_STATE_CIFSR        (9)
#define IOT_BOOT_STATE_CWJAP_Q      (10)
#define IOT_BOOT_STATE_DONE         (11)


#define MAC_ADDY    "02:51:dc:41:6f:e8"

#define COMMAND_DELAY       (10)   // 2 secs

/*
+CIFSR:STAIP,"10.155.21.2"
+CIFSR:STAMAC,"94:51:dc:41:6f:e8"
 */

// Function Prototypes
//void main(void);
void Init_Conditions(void);
void Display_Process(void);
void Init_LEDs(void);
void Carlson_StateMachine(void);

// Global Variables
volatile char slow_input_down;
extern char display_line[4][11];
extern char *display[4];
unsigned char display_mode;
extern volatile unsigned char display_changed;
extern volatile unsigned char update_display;
extern volatile unsigned int update_display_count;
extern volatile char one_time;
unsigned int test_value;
char chosen_direction;
char change;

unsigned char okay_to_look_at_switch1;
unsigned char okay_to_look_at_switch2;
unsigned char sw1_position;
unsigned char sw2_position;
volatile int count_debounce_SW1;
volatile int count_debounce_SW2;

unsigned int sw1_counter;

unsigned int Last_Time_Sequence; // identify Time_Sequence has changed
unsigned int cycle_time; // new time base used to control making shapes
unsigned int time_change; // identifier that a change has occurred
char event;
char state;
unsigned int right_motor_count;
unsigned int left_motor_count;
unsigned int segment_count;
unsigned int delay_start;

unsigned int step; // for shapes
unsigned int travel_distance;
unsigned int right_count_time;
unsigned int left_count_time;
unsigned int wheel_count_time;

unsigned int wheel_move;
char forward;


extern volatile unsigned int motion_state;
extern volatile unsigned int motion_ticks;

// Timer stuff
unsigned int Time_Sequence; // 5 = 1 sec
unsigned int T0;

// Interrupt stuff
volatile unsigned int blink_count;
volatile unsigned int display_count;

volatile unsigned int debounce_count_sw1;
volatile unsigned int debounce_count_sw2;

volatile unsigned char debounce_active_sw1;
volatile unsigned char debounce_active_sw2;

volatile unsigned char backlight_timer_enable;

volatile unsigned char switch_event;


// ADC stuff
volatile unsigned char ADC_Channel;

volatile unsigned int ADC_Thumb;
volatile unsigned int ADC_Left_Detect;
volatile unsigned int ADC_Right_Detect;

unsigned char thousands;
unsigned char hundreds;
unsigned char tens;
unsigned char ones;

// Run to line stuff
unsigned char start_run_to_line;

// Calibration
unsigned char calibration_state;
unsigned int white_val_left;
unsigned int white_val_right;
unsigned int black_val_left;
unsigned int black_val_right;
unsigned int threshold_left;
unsigned int threshold_right;

// DAC stuff
volatile unsigned int DAC_data;
volatile unsigned int dac_overflow_count;
volatile unsigned char dac_enabled;

// Serial stuff

unsigned int current_baud;

char process_buffer[25];
char pb_index;

volatile unsigned int uca0_rx_ring_wr;
volatile unsigned int uca0_rx_ring_rd;
volatile unsigned int uca0_tx_ring_wr;
volatile unsigned int uca0_tx_ring_rd;

volatile unsigned int uca1_rx_ring_wr;
volatile unsigned int uca1_rx_ring_rd;
volatile unsigned int uca1_tx_ring_wr;
volatile unsigned int uca1_tx_ring_rd;

volatile char tx_data;
volatile unsigned char tx_enable;

volatile char UCA0_Char_Rx[SMALL_RING_SIZE];
volatile char UCA0_Char_Tx[LARGE_RING_SIZE];

volatile char UCA1_Char_Rx[SMALL_RING_SIZE];
volatile char UCA1_Char_Tx[LARGE_RING_SIZE];

unsigned char splash_done;

unsigned char tx_pending;
unsigned int tx_pending_time;

unsigned int rx_char_index;

char NCSU[14];   // 2 spaces between U and #, carriage return + line feed
char baud_460800[8];
char baud_115200[8];


// IOT state globals
volatile unsigned char iot_state;
volatile unsigned int  iot_state_timer;  // Time_Sequence snapshot for delays



volatile unsigned char pc_fwd_wr;
volatile unsigned char pc_fwd_rd;


// Network info
char iot_ssid[11];
char iot_ip[16];


// IOT command execution globals
volatile unsigned char iot_cmd_state;
volatile unsigned long iot_cmd_timer;
volatile unsigned int  iot_cmd_duration;   // in Time_Sequence ticks
volatile unsigned char iot_cmd_direction;
volatile unsigned char iot_exit_request;
volatile unsigned char iot_final_display_active;

// IOT buffers
// referenced via extern in iot.c
volatile unsigned char IOT_2_PC[SMALL_RING_SIZE];
volatile unsigned int  iot_rx_wr;
volatile unsigned int  iot_rx_rd;
unsigned int           direct_iot;


volatile unsigned char PC_2_IOT[SMALL_RING_SIZE];
volatile unsigned int  usb_rx_wr;
volatile unsigned int  usb_rx_rd;
unsigned int           direct_usb;


// IOT configured flag
unsigned char iot_configured;
/* 1 = show IP / SSID until phone TCP connects or first valid command */
unsigned char iot_waiting_for_client;

volatile unsigned char wifi_got_ip;

volatile unsigned char iot_boot_state;
unsigned int  iot_boot_timer;


char iot_tx_buf[64];
volatile unsigned int iot_tx_idx;
volatile unsigned int iot_tx_len;

unsigned int iot_wait;

//50ms tick counter (incremented in Timer0 B0 ISR)
volatile unsigned long system_tick_count;

#endif /* MACROS_H_ */
