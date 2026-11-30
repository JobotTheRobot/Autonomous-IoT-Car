/*
 * serial.c
 *
 *  Created on: Mar 24, 2026
 *      Author: jobot
 */

#include "macros.h"


void Init_Serial(unsigned char baud){
    strcpy(NCSU,        " NCSU  #1 ");
    strcpy(baud_460800, "460,800"   );
    strcpy(baud_115200, "115,200"   );

    iot_rx_wr  = BEGINNING;
    iot_rx_rd  = BEGINNING;
    direct_iot = BEGINNING;

    usb_rx_wr  = BEGINNING;
    usb_rx_rd  = BEGINNING;
    direct_usb = BEGINNING;

    Init_Serial_UCA0(baud);
    Init_Serial_UCA1(baud);
    current_baud = baud;
}

void Init_Serial_UCA0(unsigned char baud){
    UCA0CTLW0  = UCSWRST;
    UCA0CTLW0 |= UCSSEL__SMCLK;
    if(baud == BAUD_115200){
        UCA0BRW   = UCA_BRW_115200;
        UCA0MCTLW = UCA_MCTLW_115200;
    } else {
        UCA0BRW   = UCA_BRW_460800;
        UCA0MCTLW = UCA_MCTLW_460800;
    }
    UCA0CTLW0 &= ~UCSWRST;
    UCA0IE    |=  UCRXIE;
}

void Init_Serial_UCA1(unsigned char baud){
    UCA1CTLW0  = UCSWRST;
    UCA1CTLW0 |= UCSSEL__SMCLK;
    if(baud == BAUD_115200){
        UCA1BRW   = UCA_BRW_115200;
        UCA1MCTLW = UCA_MCTLW_115200;
    } else {
        UCA1BRW   = UCA_BRW_460800;
        UCA1MCTLW = UCA_MCTLW_460800;
    }
    UCA1CTLW0 &= ~UCSWRST;
    UCA1IE    |=  UCRXIE;
}

// Sends AT command to ESP32 via UCA0, appends CR+LF
void IOT_Send_String(char *string){
    int i = 0;
    while(string[i] != '\0'){
        while(!(UCA0IFG & UCTXIFG));
        UCA0TXBUF = string[i++];
    }
    while(!(UCA0IFG & UCTXIFG));
    UCA0TXBUF = 0x0D;
    while(!(UCA0IFG & UCTXIFG));
    UCA0TXBUF = 0x0A;
}

#pragma vector = EUSCI_A0_VECTOR
__interrupt void eUSCI_A0_ISR(void){
    unsigned int temp;
    switch(__even_in_range(UCA0IV, 0x08)){
    case 0: break;
    case 2:
        temp = iot_rx_wr++;
        IOT_2_PC[temp] = UCA0RXBUF;
        if(iot_rx_wr >= SMALL_RING_SIZE) iot_rx_wr = BEGINNING;
        UCA1IE |= UCTXIE;
        break;
    case 4:
        UCA0TXBUF = PC_2_IOT[direct_iot++];
        if(direct_iot >= SMALL_RING_SIZE) direct_iot = BEGINNING;
        if(direct_iot == usb_rx_wr) UCA0IE &= ~UCTXIE;
        break;
    default: break;
    }
}

#pragma vector = EUSCI_A1_VECTOR
__interrupt void eUSCI_A1_ISR(void){
    unsigned int temp;
    switch(__even_in_range(UCA1IV, 0x08)){
    case 0: break;
    case 2:
        temp = usb_rx_wr++;
        PC_2_IOT[temp] = UCA1RXBUF;
        if(usb_rx_wr >= SMALL_RING_SIZE) usb_rx_wr = BEGINNING;
        UCA0IE |= UCTXIE;
        break;
    case 4:
        UCA1TXBUF = IOT_2_PC[direct_usb++];
        if(direct_usb >= SMALL_RING_SIZE) direct_usb = BEGINNING;
        if(direct_usb == iot_rx_wr) UCA1IE &= ~UCTXIE;
        break;
    default: break;
    }
}

void Serial_Display_Update(void){
    if(current_baud == BAUD_115200){
        strcpy(display_line[2], "115,200   ");
    } else {
        strcpy(display_line[2], "460,800   ");
    }
    display_changed = TRUE;
}

void Serial_Handle_SW2(void){
    if(current_baud == BAUD_115200){
        Init_Serial_UCA0(BAUD_460800);
        current_baud = BAUD_460800;
    } else {
        Init_Serial_UCA0(BAUD_115200);
        current_baud = BAUD_115200;
    }
    Serial_Display_Update();
    display_changed = TRUE;
}
