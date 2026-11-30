/*
 * display_funcs.h
 *
 *  Created on: Mar 24, 2026
 *      Author: jobot
 */

#ifndef DISPLAY_FUNCS_H_
#define DISPLAY_FUNCS_H_


void val_to_4digits(unsigned int v);
void put4(char *dst, unsigned int v);
void ADC_DisplayThumb(void);
void ADC_DisplaySensors(void);
void TimerB0_Display(void);

#define DISPLAY_MODE_OFF              (0)
#define DISPLAY_MODE_WAITING_INPUT    (1)
#define DISPLAY_MODE_REMOTE_MANUAL    (2)
#define DISPLAY_MODE_REMOTE_AUTO      (3)
#define DISPLAY_MODE_FINAL_STOP       (4)
#define DISPLAY_MODE_CALIBRATION      (5)

void DisplayMgr_Init(void);
void DisplayMgr_SetMode(unsigned char mode);
void DisplayMgr_SetIP(const char *ip);
void DisplayMgr_SetLastCommand5(const char *cmd5);
/* show=0: line 0 blank; show=1: line 0 = "ARRIVED" + two digits d0,d1 (e.g. 0,1 -> "01"). */
void DisplayMgr_SetPadArrival(unsigned char show, char d0, char d1);
void DisplayMgr_SetBlackLineEvent(const char *event_text);
void DisplayMgr_SetFinalMessage(const char *line1, const char *line2);
/* 0 = WHITE CAL, 1 = BLACK CAL, 2 = CALIBRATED (after 3rd press). */
void DisplayMgr_SetCalibrationState(unsigned char step);
void DisplayMgr_Render(void);

#endif /* DISPLAY_FUNCS_H_ */
