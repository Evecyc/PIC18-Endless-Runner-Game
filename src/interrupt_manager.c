#include <xc.h>
#include "pin_manager.h"
#include "../runner.h"
#include "interrupt_manager.h"

#define _XTAL_FREQ 4000000
extern int tick;
unsigned char seg_display[] = {
    0x44, 0x7D, 0xA4, 0x34, 0x1D, 0x16, 0x06, 0x7C, 0x04, 0x1C
};

void INTERRUPT_Initialize (void)
{
    RCONbits.IPEN = 1;      //enable Interrupt Priority mode
    INTCONbits.GIEH = 1;    //enable high priority interrupt
    INTCONbits.GIEL = 1;     //disable low priority interrupt
    INTCONbits.PEIE=1;
    INTCONbits.INT0IF=0;
    INTCONbits.INT0IE=1;
    
    // INT0 (button1) 
    INTCONbits.INT0IF = 0;  // Clear INT0 interrupt flag
    INTCONbits.INT0IE = 1;  // Enable INT0 interrupt
    INTCON2bits.INTEDG0 = 0; // INT0 ???????
    
    // INT1 (button2)
    INTCON3bits.INT1IF = 0; // Clear INT1 interrupt flag
    INTCON3bits.INT1IE = 1; // Enable INT1 interrupt
    INTCON2bits.INTEDG1 = 0; // INT1 ???????

}



void displaySevenSegment(unsigned int value){
    unsigned int tens = value / 10;
    unsigned int units = value % 10;

    //0 = off, 1 = on
    LATBbits.LATB2 = 1;
    LATBbits.LATB3 = 0;
    
    LATC = seg_display[units];
    __delay_ms(10);//0b01111011
    
    LATBbits.LATB3 = 1;
    LATBbits.LATB2 = 0;         
    
    LATC = seg_display[tens]; 
    __delay_ms(4);
    //LATC = 0;

}