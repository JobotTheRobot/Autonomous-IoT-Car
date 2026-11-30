/*
 * serial.h
 *
 *  Created on: Mar 24, 2026
 *      Author: jobot
 */

#ifndef SERIAL_H_
#define SERIAL_H_


void Init_Serial(unsigned char baud);
void Init_Serial_UCA0(unsigned char baud);
void Init_Serial_UCA1(unsigned char baud);

void UCA0_Transmit(void);
void UCA1_Transmit(void);
void UCA1_Send_String(char *string);

void Serial_Handle_SW1(void);
void Serial_Handle_SW2(void);

void Serial_Display_Update(void);
void UCA0_Process(void);

#endif /* SERIAL_H_ */
