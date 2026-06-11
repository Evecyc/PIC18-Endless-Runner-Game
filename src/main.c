#include "setting_hardaware/setting.h"
#include <stdlib.h>
#include <pic18f4520.h>
#include "stdio.h"
#include "string.h"
#include "runner.h"
#define _XTAL_FREQ 4000000

int tick;
unsigned int adcValue;
// using namespace std;

void __interrupt(high_priority) Hi_ISR(void)
{
    
    
    
    if (PIR1bits.TMR2IF==1) {
      
        
        
        PIR1bits.TMR2IF = 0;
        tick++;

        if (tick >= 1000) {     // every 1s
            if(LATDbits.LATD7==1){
                LATDbits.LATD7=0;
            }else if(LATDbits.LATD7==0){
                LATDbits.LATD7 = 1;
            }
            tick = 0;
            if (counter > 0){
                counter--;
            }
            else{
               // gameOver = 1;
                //T2CONbits.TMR2ON = 0;
            }
        }
    } 
    else if (INTCONbits.INT0IF || INTCON3bits.INT1IF){
        setTrack();
        showPosition();
    }
    PIR1bits.TMR2IF = 0;
    INTCON3bits.INT1IF = 0;
    INTCONbits.INT0IF =0;
    return;
}


void CCP_CONFIG(){
    
     // PWM mode, P1A, P1C active-high; P1B, P1D active-high
    CCP1CONbits.CCP1M = 0b1100;
    // CCP1/RC2 -> Output
    TRISC = 0;
    LATC = 0;
    
   
}

void main(void) 
{
    SYSTEM_Initialize() ;
    CCP_CONFIG();
    
    RCONbits.IPEN = 1;
    
    INTCONbits.GIE = 1;
    INTCONbits.GIEL = 1;
    PIR1bits.TMR2IF = 0;	
    IPR1bits.TMR2IP = 1;
    PIE1bits.TMR2IE = 1;
	INTCONbits.INT0IF = 0;
    INTCONbits.INT0IE = 1;
    TRISBbits.RB2 = 0;
    TRISBbits.RB3 = 0;
    tick = 0;
    CCPR1L = 0x50;
    LATCbits.LATC2 = 0;
    CCP1CONbits.DC1B = 0b01;
    TRISDbits.RD7 = 0;
    LATDbits.LATD7 = 1;
    
    LATBbits.LATB2 = 0; 
    LATBbits.LATB3 = 0; 
    
    for (int i = 0; i < 5; i++) {   // wait for stady adcValue
        adcValue = ADC_Read(track);
        __delay_ms(5);
    }
    
    int a = 0;
    while (gameOver == 0) {
        adcValue = ADC_Read(track);
        if (adcValue < 610) {
            displaySevenSegment(counter);
            
        }
        else{
            gameOver = 1;
            counter = 0;
            CCPR1L = 0x60;
            goto endings;
            break;
        }
        
        
       // Servo_SetSpeed(1500);  // ????????????
        //__delay_ms(200);
        //Servo_SetSpeed(2000);
        //__delay_ms(2);

    }
            
    if (track == 1){
        for (int i=0; i<6; i++){
            LED1_Toggle();
            __delay_ms(50);
        }
    }
    else if (track == 2){
        for (int i=0; i<6; i++){
            LED2_Toggle();
            __delay_ms(50);
        }
    }
    else{
        for (int i=0; i<6; i++){
            LED3_Toggle();
            __delay_ms(50);
        }
    }
    Clean_AllLEDSignal();
    
    endings:
    while(1);
    return;
}