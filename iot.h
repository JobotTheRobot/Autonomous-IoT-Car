/*
 * iot.h
 *
 *  Created on: Apr 9, 2026
 *      Author: jobot
 */

#ifndef IOT_H_
#define IOT_H_

void IOT_Process(void);
void IOT_Command_Execute_StateMachine(void);
void IOT_Send_String(char *string);
void IOT_Boot_StateMachine(void);
void IOT_Keepalive_Task(void);
void IOT_Enter_Jobot_Display(unsigned char blank_cmd_line);
void IOT_Leave_Jobot_Display(void);
#endif /* IOT_H_ */
