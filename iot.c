/*
 * iot.c
 *
 *  Created on: Apr 9, 2026
 *      Author: jobot
 */

#include "macros.h"

static char iot_line_buf[128];
static unsigned int iot_line_idx = 0;
static unsigned long iot_last_keepalive_tick = 0;

void IOT_Enter_Jobot_Display(unsigned char blank_cmd_line){
    iot_waiting_for_client = 0;
    if(blank_cmd_line){
        DisplayMgr_SetLastCommand5("-----");
    }
    DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_MANUAL);
    DisplayMgr_Render();
    lcd_4line();
}

void IOT_Leave_Jobot_Display(void){
    if(iot_final_display_active){
        return;
    }
    iot_waiting_for_client = 1;
    DisplayMgr_SetMode(DISPLAY_MODE_WAITING_INPUT);
    DisplayMgr_Render();
    IOT_Send_String("AT+CIFSR");
}

void IOT_Keepalive_Task(void){
    unsigned long elapsed_ticks;

    if(!iot_configured){
        return;
    }

    elapsed_ticks = system_tick_count - iot_last_keepalive_tick;
    if(elapsed_ticks < 50u){
        return;
    }

    iot_last_keepalive_tick = system_tick_count;
    IOT_Send_String("AT+PING=\"8.8.8.8\"");
}

void IOT_Process(void){
    unsigned char incoming;
    unsigned int  i;
    char          pin_check[5];
    char          direction;
    char          time_str[5];
    unsigned int  time_val;
    char         *colon_ptr;
    char         *cmd_ptr;

    // Nothing new from ESP32
    if(iot_rx_wr == iot_rx_rd) return;

    incoming = IOT_2_PC[iot_rx_rd++];
    if(iot_rx_rd >= SMALL_RING_SIZE) iot_rx_rd = BEGINNING;

    // Accumulate into line buffer
    if(iot_line_idx < 127){
        iot_line_buf[iot_line_idx++] = incoming;
        iot_line_buf[iot_line_idx]   = '\0';
    } else {
        iot_line_idx = 0;
        iot_line_buf[0] = '\0';
    }

    // Process complete line on newline
    if(incoming != '\n') return;

    //------------------------------------------------------------------
    // TCP client joined mux link (e.g. "0,CONNECT") — ESP AT; else first +IPD switches UI
    //------------------------------------------------------------------
    if(iot_waiting_for_client && strstr(iot_line_buf, ",CONNECT") != 0){
        IOT_Enter_Jobot_Display(1);
    }

    //------------------------------------------------------------------
    // +IPD - incoming TCP command from Java client
    // Format: +IPD,0,N:^1234F0010
    //------------------------------------------------------------------
    if(strstr(iot_line_buf, "+IPD") != 0){
        colon_ptr = strchr(iot_line_buf, ':');
        if(colon_ptr != 0){
            cmd_ptr = colon_ptr + 1;
            if(cmd_ptr[0] == '^'){
                cmd_ptr++;
                // Validate PIN
                for(i = 0; i < IOT_PIN_LENGTH; i++) pin_check[i] = cmd_ptr[i];
                pin_check[IOT_PIN_LENGTH] = '\0';

                if(strncmp(pin_check, IOT_SECRET_PIN, IOT_PIN_LENGTH) == 0){
                    char cmd5[6];
                    cmd_ptr  += IOT_PIN_LENGTH;
                    direction  = cmd_ptr[0];
                    cmd_ptr++;

                    /* Pad: P, then one or two pad digits, optional #, then 4 duration digits.
                     *  ^...P01...  => pad 1, line 0 "ARRIVED 01" (two-digit form).
                     *  Single digit P5 => treat as 05, value 1-8. P0 / P00 => not on pad. */
                    if(direction == 'P'){
                        const char *p = cmd_ptr;
                        unsigned int pad_val;
                        char         d0;
                        char         d1;

                        if(p[0] >= '0' && p[0] <= '9' && p[1] >= '0' && p[1] <= '9'){
                            d0 = p[0];
                            d1 = p[1];
                            pad_val = (unsigned int)((p[0] - '0') * 10 + (p[1] - '0'));
                            p += 2;
                        } else if(p[0] >= '0' && p[0] <= '9'){
                            d0 = '0';
                            d1 = p[0];
                            pad_val = (unsigned int)(p[0] - '0');
                            p += 1;
                        } else {
                            d0 = d1 = '0';
                            pad_val = 0;
                        }
                        if(p[0] == '#'){
                            p++;
                        }
                        for(i = 0; i < 4; i++){
                            time_str[i] = (p[i] >= '0' && p[i] <= '9')
                                ? p[i] : '0';
                        }
                        time_str[4] = '\0';
                        time_val = (unsigned int)atoi(time_str);

                        if(iot_waiting_for_client){
                            IOT_Enter_Jobot_Display(0);
                        }
                        if(pad_val >= 1u && pad_val <= 8u){
                            DisplayMgr_SetPadArrival(1, d0, d1);
                            cmd5[0] = 'P';
                            cmd5[1] = d0;
                            cmd5[2] = d1;
                            cmd5[3] = time_str[0];
                            cmd5[4] = time_str[1];
                        } else {
                            DisplayMgr_SetPadArrival(0, '0', '0');
                            cmd5[0] = 'P';
                            cmd5[1] = d0;
                            cmd5[2] = d1;
                            cmd5[3] = time_str[0];
                            cmd5[4] = time_str[1];
                        }
                        cmd5[5] = '\0';
                        DisplayMgr_SetLastCommand5(cmd5);
                        DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_MANUAL);
                        DisplayMgr_Render();
                        Motors_Stop();
                        iot_cmd_state = IOT_CMD_STATE_IDLE;
                        iot_cmd_direction = 0;
                    } else {
                        /* Standard motion: direction + 4-digit duration in ticks. */
                        for(i = 0; i < 4; i++){
                            time_str[i] = (cmd_ptr[i] >= '0' && cmd_ptr[i] <= '9')
                                ? cmd_ptr[i] : '0';
                        }
                        time_str[4] = '\0';
                        time_val = (unsigned int)atoi(time_str);

                        if(iot_waiting_for_client){
                            IOT_Enter_Jobot_Display(0);
                        }
                        if(direction == 'G'){
                            iot_cmd_direction = direction;
                            strcpy(cmd5, "GO");
                            DisplayMgr_SetLastCommand5(cmd5);
                            DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_MANUAL);
                            DisplayMgr_Render();
                            Motors_SetSpeed(IOT_SPEED_FWD_L, IOT_SPEED_FWD_R);
                            iot_cmd_state = IOT_CMD_STATE_CONT_FWD;
                            iot_cmd_timer = system_tick_count;
                            iot_cmd_duration = 0;
                            display_changed = TRUE;
                        } else if(direction == 'S'){
                            strcpy(cmd5, "STOP ");
                            DisplayMgr_SetLastCommand5(cmd5);
                            DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_MANUAL);
                            DisplayMgr_Render();
                            Motors_Stop();
                            iot_cmd_state = IOT_CMD_STATE_IDLE;
                            iot_cmd_direction = 0;
                            iot_cmd_duration = 0;
                            iot_exit_request = 0;
                            iot_final_display_active = 0;
                            display_changed = TRUE;
                        } else {
                            iot_cmd_direction = direction;
                            cmd5[0] = direction;
                            cmd5[1] = time_str[0];
                            cmd5[2] = time_str[1];
                            cmd5[3] = time_str[2];
                            cmd5[4] = time_str[3];
                            cmd5[5] = '\0';
                            DisplayMgr_SetLastCommand5(cmd5);
                            DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_MANUAL);
                            DisplayMgr_Render();

                            switch(direction){
                            case 'A': /* timed forward, then show ARRIVED 08 */
                            case 'E': /* exit: timed forward then stop (same motion as F) */
                            case 'F':
                                Motors_SetSpeed(IOT_SPEED_FWD_L, IOT_SPEED_FWD_R);
                                break;
                            case 'B':
                                Motors_SetSpeed(IOT_SPEED_REV_L, IOT_SPEED_REV_R);
                                break;
                            case 'R':
                                Motors_SetSpeed(IOT_SPEED_TURN_R_L, IOT_SPEED_TURN_R_R);
                                break;
                            case 'L':
                                Motors_SetSpeed(IOT_SPEED_TURN_L_L, IOT_SPEED_TURN_L_R);
                                break;
                            case 'N':
                                Motors_SetSpeed(IOT_SPEED_TURN_REV_R_L, IOT_SPEED_TURN_REV_R_R);
                                break;
                            case 'M':
                                Motors_SetSpeed(IOT_SPEED_TURN_REV_L_L, IOT_SPEED_TURN_REV_L_R);
                                break;
                            case 'Q':
                                IR_Emitter_On();
                                /* Save turn duration; start timed arc then intercept drive. */
                                iot_exit_request = 0;
                                iot_final_display_active = 0;
                                iot_cmd_duration  = time_val;
                                iot_cmd_timer     = system_tick_count;
                                iot_cmd_state     = IOT_CMD_STATE_SEQ_BL_START;
                                DisplayMgr_SetBlackLineEvent("BL Start ");
                                DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_AUTO);
                                DisplayMgr_Render();
                                display_changed   = TRUE;
                                break;
                            case 'X':
                                /* Exit request for Q sequence: handled in BL_CIRCLE. */
                                iot_exit_request = 1;
                                DisplayMgr_SetBlackLineEvent("BL Exit  ");
                                DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_AUTO);
                                DisplayMgr_Render();
                                display_changed = TRUE;
                                Motors_Stop();
                                break;
                            default:
                                Motors_Stop();
                                break;
                            }
                            if(direction != 'Q'){
                                iot_cmd_duration  = time_val;
                                iot_cmd_state     = IOT_CMD_STATE_MOVING;
                                iot_cmd_timer     = system_tick_count;
                            }
                        }
                    }
                }
            }
        }
    }

    //------------------------------------------------------------------
    // STAIP - IP address from AT+CIFSR
    // Format: +CIFSR:STAIP,"10.153.20.68"
    //------------------------------------------------------------------
    if(strstr(iot_line_buf, "STAIP") != 0){
        char *ip_start = strchr(iot_line_buf, '"');
        if(ip_start != 0){
            ip_start++;
            char *ip_end = strchr(ip_start, '"');
            if(ip_end != 0 && ip_end > ip_start){
                unsigned int ip_len = (unsigned int)(ip_end - ip_start);
                if(ip_len > 15) ip_len = 15;
                strncpy(iot_ip, ip_start, ip_len);
                iot_ip[ip_len] = '\0';
                DisplayMgr_SetIP(iot_ip);

                if(iot_waiting_for_client && !iot_final_display_active){
                    DisplayMgr_SetMode(DISPLAY_MODE_WAITING_INPUT);
                    DisplayMgr_Render();
                    lcd_4line();
                }
            }
        }
    }

    //------------------------------------------------------------------
    // +CWJAP - SSID from AT+CWJAP?
    // Format: +CWJAP:"ncsu","mac",...
    //------------------------------------------------------------------
    if(strstr(iot_line_buf, "+CWJAP:") != 0){
        char *s = strchr(iot_line_buf, '"');
        if(s != 0){
            s++;
            char *e = strchr(s, '"');
            if(e != 0){
                unsigned int len = (unsigned int)(e - s);
                if(len > 10) len = 10;
                strncpy(iot_ssid, s, len);
                iot_ssid[len] = '\0';
                if(iot_waiting_for_client && !iot_final_display_active){
                    DisplayMgr_SetMode(DISPLAY_MODE_WAITING_INPUT);
                    DisplayMgr_Render();
                }
            }
        }
    }

    //------------------------------------------------------------------
    // CLOSED - TCP client disconnected, restart server
    //------------------------------------------------------------------
    if(strstr(iot_line_buf, "CLOSED") != 0){
        IOT_Send_String("AT+CIPMUX=1");
        IOT_Send_String("AT+CIPSERVER=1," IOT_PORT_NUMBER);
        IOT_Leave_Jobot_Display();
    }

    //------------------------------------------------------------------
    // WIFI GOT IP - must check before clearing iot_line_buf
    //------------------------------------------------------------------
    if(strstr(iot_line_buf, "WIFI GOT IP") != 0){
        wifi_got_ip = TRUE;
        IOT_Send_String("AT+CIFSR");
    }

    iot_line_idx = 0;
    iot_line_buf[0] = '\0';
}

//------------------------------------------------------------------
// IOT_Command_Execute_StateMachine
// Called every main loop; stops motors when duration expires
// system_tick_count: 20 counts = 1 s (50 ms per tick)
//------------------------------------------------------------------
void IOT_Command_Execute_StateMachine(void){ // tighten turn radius, go back to line if on white
    unsigned long       elapsed;
    unsigned char       left_on_black;
    unsigned char       right_on_black;

    switch(iot_cmd_state){
    case IOT_CMD_STATE_IDLE:
        break;
    case IOT_CMD_STATE_MOVING:
        elapsed = (unsigned long)(system_tick_count - iot_cmd_timer);
        if(elapsed >= (unsigned long)iot_cmd_duration){
            Motors_Stop();
            if(iot_cmd_direction == 'E'){
                DisplayMgr_SetMode(DISPLAY_MODE_FINAL_STOP);
                DisplayMgr_SetFinalMessage("    GG    ", "    EZ    ");
                DisplayMgr_Render();
                display_changed = TRUE;
                iot_final_display_active = 1;
            } else if(iot_cmd_direction == 'A'){
                DisplayMgr_SetPadArrival(1, '0', '8');
                DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_MANUAL);
                DisplayMgr_Render();
                lcd_4line();
                display_changed = TRUE;
            } else {
                DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_MANUAL);
                DisplayMgr_Render();
                lcd_4line();
                display_changed = TRUE;
            }
            iot_cmd_state = IOT_CMD_STATE_IDLE;
        }
        break;
    case IOT_CMD_STATE_CONT_FWD:
        Motors_SetSpeed(IOT_SPEED_FWD_L, IOT_SPEED_FWD_R);
        break;
    case IOT_CMD_STATE_SEQ_BL_START:
        /* BL Start: timed right arc before intercept. */
        Motors_SetSpeed(IOT_SPEED_ARC_R_L, IOT_SPEED_ARC_R_R);
        DisplayMgr_SetBlackLineEvent("BL Start ");
        DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_AUTO);
        display_changed = TRUE;
        elapsed = (unsigned long)(system_tick_count - iot_cmd_timer);

        if(elapsed >= iot_cmd_duration){
            Motors_Stop();
            iot_cmd_timer = system_tick_count;
            DisplayMgr_SetBlackLineEvent("Intercept ");
            DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_AUTO);
            DisplayMgr_Render();
            display_changed = TRUE;
            iot_cmd_state = IOT_CMD_STATE_SEQ_BL_INTERCEPT;
        }
        break;
    case IOT_CMD_STATE_SEQ_BL_INTERCEPT:
        /* Intercept: straight drive until both sensors hit black. */
        Motors_SetSpeed(IOT_SPEED_FWD_L, IOT_SPEED_FWD_R);
        DisplayMgr_SetBlackLineEvent("Intercept ");
        DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_AUTO);
        display_changed = TRUE;
        left_on_black  = (ADC_Left_Detect  > threshold_left);
        right_on_black = (ADC_Right_Detect > threshold_right);

        if(left_on_black && right_on_black){
            Motors_Stop();
            iot_cmd_timer = system_tick_count;
            DisplayMgr_SetBlackLineEvent("Intercept ");
            DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_AUTO);
            DisplayMgr_Render();
            display_changed = TRUE;
            iot_cmd_state = IOT_CMD_STATE_SEQ_PAUSE_INTERCEPT;
        }
        break;
    case IOT_CMD_STATE_SEQ_PAUSE_INTERCEPT:
        Motors_Stop();
        DisplayMgr_SetBlackLineEvent("Intercept ");
        DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_AUTO);
        display_changed = TRUE;
        elapsed = (unsigned long)(system_tick_count - iot_cmd_timer);
        if(elapsed >= IOT_Q_TA_PAUSE_TICKS){
            iot_cmd_timer = system_tick_count;
            DisplayMgr_SetBlackLineEvent("BL Turn  ");
            DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_AUTO);
            DisplayMgr_Render();
            display_changed = TRUE;
            iot_cmd_state = IOT_CMD_STATE_SEQ_BL_TURN;
        }
        break;
    case IOT_CMD_STATE_SEQ_BL_TURN:
        Motors_SetSpeed(IOT_SPEED_TURN_L_L, IOT_SPEED_TURN_L_R);
        DisplayMgr_SetBlackLineEvent("BL Turn  ");
        DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_AUTO);
        display_changed = TRUE;
        elapsed = (unsigned long)(system_tick_count - iot_cmd_timer);
        if(elapsed >= IOT_Q_TURN_TICKS){ // 1 sec
            Motors_Stop();
            iot_cmd_timer = system_tick_count;
            DisplayMgr_SetBlackLineEvent("BL Turn  ");
            DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_AUTO);
            DisplayMgr_Render();
            display_changed = TRUE;
            iot_cmd_state = IOT_CMD_STATE_SEQ_PAUSE_TURN;
        }
        break;
    case IOT_CMD_STATE_SEQ_PAUSE_TURN:
        Motors_Stop();
        DisplayMgr_SetBlackLineEvent("BL Turn  ");
        DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_AUTO);
        display_changed = TRUE;
        elapsed = (unsigned long)(system_tick_count - iot_cmd_timer);
        if(elapsed >= IOT_Q_TA_PAUSE_TICKS){
            iot_cmd_timer = system_tick_count;
            DisplayMgr_SetBlackLineEvent("BL Travel");
            DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_AUTO);
            DisplayMgr_Render();
            display_changed = TRUE;
            iot_cmd_state = IOT_CMD_STATE_SEQ_BL_TRAVEL;
        }
        break;
    case IOT_CMD_STATE_SEQ_BL_TRAVEL:
        DisplayMgr_SetBlackLineEvent("BL Travel");
        DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_AUTO);
        display_changed = TRUE;
        Run_Line_Following();
        elapsed = (unsigned long)(system_tick_count - iot_cmd_timer);
        if(elapsed >= IOT_Q_TRAVEL_TICKS){
            Motors_Stop();
            iot_cmd_timer = system_tick_count;
            DisplayMgr_SetBlackLineEvent("BL Circle");
            DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_AUTO);
            DisplayMgr_Render();
            display_changed = TRUE;
            iot_cmd_state = IOT_CMD_STATE_SEQ_PAUSE_TRAVEL;
        }
        break;
    case IOT_CMD_STATE_SEQ_PAUSE_TRAVEL:
        Motors_Stop();
        DisplayMgr_SetBlackLineEvent("BL Circle");
        DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_AUTO);
        display_changed = TRUE;
        elapsed = (unsigned long)(system_tick_count - iot_cmd_timer);
        if(elapsed >= IOT_Q_TA_PAUSE_TICKS){
            iot_cmd_timer = system_tick_count;
            DisplayMgr_SetBlackLineEvent("BL Circle");
            DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_AUTO);
            DisplayMgr_Render();
            display_changed = TRUE;
            iot_cmd_state = IOT_CMD_STATE_SEQ_BL_CIRCLE;
        }
        break;
    case IOT_CMD_STATE_SEQ_BL_CIRCLE:
        DisplayMgr_SetBlackLineEvent("BL Circle");
        DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_AUTO);
        display_changed = TRUE;
        Run_Line_Following();
        if(iot_exit_request){
            iot_exit_request = 0;
            Motors_Stop();
            iot_cmd_timer = system_tick_count;
            DisplayMgr_SetBlackLineEvent("BL Exit  ");
            DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_AUTO);
            DisplayMgr_Render();
            display_changed = TRUE;
            iot_cmd_state = IOT_CMD_STATE_SEQ_PAUSE_CIRCLE;
        }
        break;
    case IOT_CMD_STATE_SEQ_PAUSE_CIRCLE:
        Motors_Stop();
        DisplayMgr_SetBlackLineEvent("BL Exit  ");
        DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_AUTO);
        display_changed = TRUE;
        elapsed = (unsigned long)(system_tick_count - iot_cmd_timer);
        if(elapsed >= IOT_Q_TA_PAUSE_TICKS){
            iot_cmd_timer = system_tick_count;
            DisplayMgr_SetBlackLineEvent("BL Exit  ");
            DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_AUTO);
            DisplayMgr_Render();
            display_changed = TRUE;
            iot_cmd_state = IOT_CMD_STATE_SEQ_BL_EXIT;
        }
        break;
    case IOT_CMD_STATE_SEQ_BL_EXIT:
        Motors_SetSpeed(IOT_SPEED_FWD_L, IOT_SPEED_FWD_R);
        DisplayMgr_SetBlackLineEvent("BL Exit  ");
        DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_AUTO);
        display_changed = TRUE;
        elapsed = (unsigned long)(system_tick_count - iot_cmd_timer);
        if(elapsed >= IOT_Q_EXIT_TICKS){
            Motors_Stop();
            DisplayMgr_SetBlackLineEvent("BL Stop  ");
            DisplayMgr_SetMode(DISPLAY_MODE_REMOTE_AUTO);
            DisplayMgr_Render();
            display_changed = TRUE;
            iot_cmd_state = IOT_CMD_STATE_SEQ_STOP;
        }
        break;
    case IOT_CMD_STATE_SEQ_STOP:
        Motors_Stop();
        DisplayMgr_SetBlackLineEvent("BL Stop  ");
        DisplayMgr_SetMode(DISPLAY_MODE_FINAL_STOP);
        DisplayMgr_SetFinalMessage("    GG    ", "    EZ    ");
        DisplayMgr_Render();
        display_changed = TRUE;
        iot_final_display_active = 1;
        iot_cmd_state = IOT_CMD_STATE_IDLE;
        break;
    default:
        break;
    }
}

void IOT_Boot_StateMachine(void){
    static unsigned char iot_boot_process = 0;
    static unsigned char next_state = 0;

    if(Time_Sequence >= 10 && !iot_configured){
        switch(iot_boot_process){

        case 0:
            IOT_Send_String("AT+CWMODE=1");
            next_state = 1;
            iot_boot_process = 6;
            iot_wait = 0;
            strcpy(display_line[3], "CWMODE    ");
            display_changed = TRUE;
            break;

        case 1:
            IOT_Send_String("AT+CWJAP=\"ncsu\",\"\"");
            next_state = 2;
            iot_boot_process = 6;
            iot_wait = 0;
            strcpy(display_line[3], "CWJAP     ");
            display_changed = TRUE;
            break;

        case 2:
            IOT_Send_String("AT+CIPSERVER=0");
            next_state = 3;
            iot_boot_process = 6;
            iot_wait = 0;
            strcpy(display_line[3], "SRV OFF   ");
            display_changed = TRUE;
            break;

        case 3:
            IOT_Send_String("AT+CIPMUX=1");
            next_state = 4;
            iot_boot_process = 6;
            iot_wait = 0;
            strcpy(display_line[3], "CIPMUX    ");
            display_changed = TRUE;
            break;

        case 4:
            IOT_Send_String("AT+CIPSERVER=1," IOT_PORT_NUMBER);
            next_state = 5;
            iot_boot_process = 6;
            iot_wait = 0;
            strcpy(display_line[3], "CIPSERVER ");
            display_changed = TRUE;
            break;

        case 5:
            IOT_Send_String("AT+CIFSR");
            next_state = 6;  // go to wait then done
            iot_boot_process = 6;
            iot_wait = 0;
            strcpy(display_line[3], "CIFSR     ");
            display_changed = TRUE;
            break;

        case 6:
            if(iot_wait > COMMAND_DELAY){
                if(next_state == 6){
                    IOT_Send_String("AT+CWJAP?");
                    IOT_Send_String("AT+CIFSR");
                    iot_configured = 1;
                    /* Leave LCD content to +CWJAP? / STAIP handlers so IP stays visible */
                    display_changed = TRUE;
                } else {
                    iot_boot_process = next_state;
                    iot_wait = 0;
                }
            }
            break;

        default: break;
        }
    }
}
