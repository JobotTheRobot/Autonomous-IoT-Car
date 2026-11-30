/*
 * movement.h
 *
 *  Created on: Feb 18, 2026
 *      Author: jobot
 */

#ifndef MOVEMENT_H_
#define MOVEMENT_H_

void Motors_Stop();
void Motors_Forward();
void Motors_Reverse();
void Motors_Spin_CW();
void Motors_Spin_CCW();
void Check_Motors();
void Run_Straight();
void Run_Circle();
void Run_Figure8();
void Run_Triangle();
void wait_case();
void start_case();
void run_case_straight();
void run_case_circle();
void run_case_figure8();
void run_case_triangle();
void end_case();

unsigned int SpeedToDuty(int speed);
void Run_To_Line(void);
void Run_Line_Following(void);

void Calibrate(void);

void Run_Motion_Sequence();

void Motors_SetSpeed(int left, int right);

#endif /* MOVEMENT_H_ */
