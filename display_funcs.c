/*
 * display_funcs.c
 *
 *  Created on: Mar 24, 2026
 *      Author: jobot
 */

#include "macros.h"

void val_to_4digits(unsigned int v){
    unsigned char th=0,hu=0,te=0;

    while (v >= 1000) { v -= 1000; th++; }
    while (v >= 100)  { v -= 100;  hu++; }
    while (v >= 10)   { v -= 10;   te++; }

    thousands = th;
    hundreds = hu;
    tens = te;
    ones = (unsigned char)v;
}

void put4(char *dst, unsigned int v){
    val_to_4digits(v);
    dst[0] = (char)('0' + thousands);
    dst[1] = (char)('0' + hundreds);
    dst[2] = (char)('0' + tens);
    dst[3] = (char)('0' + ones);
}


void put_time(char *s, unsigned int ticks){
    unsigned int whole = 0;
    unsigned int rem = ticks;
    unsigned int tens = 0;
    unsigned int hundreds = 0;

    while(rem >= 5){
        rem -= 5;
        whole++;
    }

    while(whole >= 10){
        whole -= 10;
        tens++;
    }

    while(tens >= 10){
        tens -= 10;
        hundreds++;
    }

    // cap at 999.8
    if(hundreds > 9){
        s[0] = '9';
        s[1] = '9';
        s[2] = '9';
        s[3] = '.';
        s[4] = '8';
        s[5] = '\0';
        return;
    }

    s[0] = (char)('0' + hundreds);
    s[1] = (char)('0' + tens);
    s[2] = (char)('0' + whole);
    s[3] = '.';

    switch(rem){
    case 0: s[4] = '0'; break;
    case 1: s[4] = '2'; break;
    case 2: s[4] = '4'; break;
    case 3: s[4] = '6'; break;
    default: s[4] = '8'; break;
    }

    s[5] = '\0';
}

void ADC_DisplayThumb(void){
    display_line[1][0] = 'T';
    display_line[1][1] = ':';
    display_line[1][2] = ' ';
    put4(&display_line[1][3], ADC_Thumb);

    display_line[1][7] = ' ';
    display_line[1][8] = ' ';
    display_line[1][9] = ' ';
    display_line[1][10] = '\0';
    display_changed = TRUE;
}

void ADC_DisplaySensors(void){
    display_line[2][0] = 'L';
    display_line[2][1] = ':';
    display_line[2][2] = ' ';
    put4(&display_line[2][3], ADC_Left_Detect);

    display_line[2][7] = ' ';
    display_line[2][8] = ' ';
    display_line[2][9] = ' ';
    display_line[2][10] = '\0';

    display_line[3][0] = 'R';
    display_line[3][1] = ':';
    display_line[3][2] = ' ';
    put4(&display_line[3][3], ADC_Right_Detect);

    display_line[3][7] = ' ';
    display_line[3][8] = ' ';
    display_line[3][9] = ' ';
    display_line[3][10] = '\0';

    display_changed = TRUE;
}

void TimerB0_Display(void){
    unsigned int time_val = Time_Sequence - T0;

    display_line[1][0] = 'T';
    display_line[1][1] = ':';
    display_line[1][2] = ' ';
    put_time(&display_line[1][3], time_val);

    display_line[1][8] = ' ';
    display_line[1][9] = ' ';
    display_line[1][10] = '\0';
    display_changed = TRUE;
}

static unsigned char display_mgr_mode = DISPLAY_MODE_OFF;
static unsigned char display_mgr_cal_state = 0;
static char display_mgr_ip[16] = "0.0.0.0";
static char display_mgr_cmd5[6] = "-----";
static unsigned char display_mgr_pad_show = 0;
static char display_mgr_pad_d0 = '0';
static char display_mgr_pad_d1 = '0';
static char display_mgr_bl_event[11] = "BL Start  ";
static char display_mgr_final_l1[11] = "   GG EZ  ";
static char display_mgr_final_l2[11] = "          ";

static void display_render_bottom_cmd_seconds(void);

static void display_copy_10(char *dst, const char *src){
    unsigned int i = 0;
    while(i < 10 && src[i] != '\0'){
        dst[i] = src[i];
        i++;
    }
    while(i < 10){
        dst[i++] = ' ';
    }
    dst[10] = '\0';
}

static void display_ip_to_lines(char *line_a, char *line_b){
    unsigned int i = 0;
    while(i < 10){
        if(display_mgr_ip[i] == '\0'){
            break;
        }
        line_a[i] = display_mgr_ip[i];
        i++;
    }
    while(i < 10){
        line_a[i++] = ' ';
    }
    line_a[10] = '\0';

    i = 0;
    while(i < 10){
        char c = display_mgr_ip[10 + i];
        if(c == '\0'){
            break;
        }
        line_b[i] = c;
        i++;
    }
    while(i < 10){
        line_b[i++] = ' ';
    }
    line_b[10] = '\0';
}

void DisplayMgr_Init(void){
    display_mgr_mode = DISPLAY_MODE_OFF;
    display_mgr_cal_state = 0;
    strcpy(display_mgr_ip, "0.0.0.0");
    strcpy(display_mgr_cmd5, "-----");
    display_mgr_pad_show = 0;
    display_mgr_pad_d0 = '0';
    display_mgr_pad_d1 = '0';
    strcpy(display_mgr_bl_event, "BL Start  ");
    strcpy(display_mgr_final_l1, "   GG EZ  ");
    strcpy(display_mgr_final_l2, "          ");
}

void DisplayMgr_SetMode(unsigned char mode){
    display_mgr_mode = mode;
}

void DisplayMgr_SetIP(const char *ip){
    unsigned int i = 0;
    while(i < 15 && ip[i] != '\0'){
        display_mgr_ip[i] = ip[i];
        i++;
    }
    display_mgr_ip[i] = '\0';
}

void DisplayMgr_SetLastCommand5(const char *cmd5){
    unsigned int i = 0;
    while(i < 5 && cmd5[i] != '\0'){
        display_mgr_cmd5[i] = cmd5[i];
        i++;
    }
    while(i < 5){
        display_mgr_cmd5[i++] = '-';
    }
    display_mgr_cmd5[5] = '\0';
}

void DisplayMgr_SetPadArrival(unsigned char show, char d0, char d1){
    display_mgr_pad_show = show;
    if(show){
        display_mgr_pad_d0 = d0;
        display_mgr_pad_d1 = d1;
    }
}

void DisplayMgr_SetBlackLineEvent(const char *event_text){
    display_copy_10(display_mgr_bl_event, event_text);
}

void DisplayMgr_SetFinalMessage(const char *line1, const char *line2){
    display_copy_10(display_mgr_final_l1, line1);
    display_copy_10(display_mgr_final_l2, line2);
}

void DisplayMgr_SetCalibrationState(unsigned char step){
    if(step > 2){
        display_mgr_cal_state = 2;
    } else {
        display_mgr_cal_state = step;
    }
}

/* Seconds from monotonic 50ms tick counter (avoids 50s wrap in Time_Sequence). */
static void display_seconds_from_run_clock(unsigned int *h, unsigned int *t, unsigned int *o){
    unsigned long s = system_tick_count / 5u;
    if(s > 999u){
        s = 999u;
    }
    *h = (unsigned int)(s / 100u);
    *t = (unsigned int)((s / 10u) % 10u);
    *o = (unsigned int)(s % 10u);
}

static void display_render_bottom_cmd_seconds(void){
    unsigned int sec_h;
    unsigned int sec_t;
    unsigned int sec_o;
    display_seconds_from_run_clock(&sec_h, &sec_t, &sec_o);

    if(display_mgr_mode == DISPLAY_MODE_FINAL_STOP){
        display_line[3][0] = 'T';
        display_line[3][1] = 'i';
        display_line[3][2] = 'm';
        display_line[3][3] = 'e';
        display_line[3][4] = ':';
        display_line[3][5] = (char)('0' + sec_h);
        display_line[3][6] = (char)('0' + sec_t);
        display_line[3][7] = (char)('0' + sec_o);
        display_line[3][8] = 's';
        display_line[3][9] = ' ';
    } else {
        display_line[3][0] = display_mgr_cmd5[0];
        display_line[3][1] = display_mgr_cmd5[1];
        display_line[3][2] = display_mgr_cmd5[2];
        display_line[3][3] = display_mgr_cmd5[3];
        display_line[3][4] = display_mgr_cmd5[4];
        display_line[3][5] = ' ';
        display_line[3][6] = (char)('0' + sec_h);
        display_line[3][7] = (char)('0' + sec_t);
        display_line[3][8] = (char)('0' + sec_o);
        display_line[3][9] = 's';
    }
    display_line[3][10] = '\0';
    display_changed = TRUE;
}

void DisplayMgr_Render(void){
    if(display_mgr_mode == DISPLAY_MODE_OFF){
        return;
    }

    if(display_mgr_mode == DISPLAY_MODE_WAITING_INPUT){
        strcpy(display_line[0], "Waiting   ");
        strcpy(display_line[1], "for input ");
        display_ip_to_lines(display_line[2], display_line[3]);
        display_changed = TRUE;
        return;
    }

    if(display_mgr_mode == DISPLAY_MODE_CALIBRATION){
        if(display_mgr_cal_state == 0){
            strcpy(display_line[0], "WHITE CAL ");
        } else if(display_mgr_cal_state == 1){
            strcpy(display_line[0], "BLACK CAL ");
        } else {
            strcpy(display_line[0], "CALIBRATED");
        }
        display_ip_to_lines(display_line[1], display_line[2]);
        display_render_bottom_cmd_seconds();
        return;
    }

    if(display_mgr_mode == DISPLAY_MODE_REMOTE_MANUAL){
        if(display_mgr_pad_show){
            /* "ARRIVED 01" — 7 letters + space + 2 pad digits, 10 columns. */
            display_line[0][0] = 'A';
            display_line[0][1] = 'R';
            display_line[0][2] = 'R';
            display_line[0][3] = 'I';
            display_line[0][4] = 'V';
            display_line[0][5] = 'E';
            display_line[0][6] = 'D';
            display_line[0][7] = ' ';
            display_line[0][8] = display_mgr_pad_d0;
            display_line[0][9] = display_mgr_pad_d1;
            display_line[0][10] = '\0';
        } else {
            strcpy(display_line[0], "          ");
        }
        display_ip_to_lines(display_line[1], display_line[2]);
    } else if(display_mgr_mode == DISPLAY_MODE_REMOTE_AUTO){
        display_copy_10(display_line[0], display_mgr_bl_event);
        display_ip_to_lines(display_line[1], display_line[2]);
    } else if(display_mgr_mode == DISPLAY_MODE_FINAL_STOP){
        strcpy(display_line[0], "BL Stop   ");
        display_copy_10(display_line[1], display_mgr_final_l1);
        display_copy_10(display_line[2], display_mgr_final_l2);
    }

    display_render_bottom_cmd_seconds();
}


