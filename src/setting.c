// CONFIG1H
#pragma config OSC = INTIO67      // Oscillator Selection bits (HS oscillator)
#pragma config FCMEN = OFF      // Fail-Safe Clock Monitor Enable bit (Fail-Safe Clock Monitor disabled)
#pragma config IESO = ON       // Internal/External Oscillator Switchover bit (Oscillator Switchover mode disabled)

// CONFIG2L
#pragma config PWRT = OFF       // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOREN = SBORDIS  // Brown-out Reset Enable bits (Brown-out Reset enabled in hardware only (SBOREN is disabled))
#pragma config BORV = 3         // Brown Out Reset Voltage bits (Minimum setting)

// CONFIG2H
#pragma config WDT = OFF        // Watchdog Timer Enable bit (WDT disabled (control is placed on the SWDTEN bit))
#pragma config WDTPS = 1        // Watchdog Timer Postscale Select bits (1:1)

// CONFIG3H
#pragma config CCP2MX = PORTC   // CCP2 MUX bit (CCP2 input/output is multiplexed with RC1)
#pragma config PBADEN = ON      // PORTB A/D Enable bit (PORTB<4:0> pins are configured as analog input channels on Reset)
#pragma config LPT1OSC = OFF    // Low-Power Timer1 Oscillator Enable bit (Timer1 configured for higher power operation)
#pragma config MCLRE = ON       // MCLR Pin Enable bit (MCLR pin enabled; RE3 input pin disabled)

// CONFIG4L
#pragma config STVREN = ON      // Stack Full/Underflow Reset Enable bit (Stack full/underflow will cause Reset)
#pragma config LVP = OFF         // Single-Supply ICSP Enable bit (Single-Supply ICSP enabled)
#pragma config XINST = OFF      // Extended Instruction Set Enable bit (Instruction set extension and Indexed Addressing mode disabled (Legacy mode))

// CONFIG5L
#pragma config CP0 = OFF        // Code Protection bit (Block 0 (000800-001FFFh) not code-protected)
#pragma config CP1 = OFF        // Code Protection bit (Block 1 (002000-003FFFh) not code-protected)
#pragma config CP2 = OFF        // Code Protection bit (Block 2 (004000-005FFFh) not code-protected)
#pragma config CP3 = OFF        // Code Protection bit (Block 3 (006000-007FFFh) not code-protected)

// CONFIG5H
#pragma config CPB = OFF        // Boot Block Code Protection bit (Boot block (000000-0007FFh) not code-protected)
#pragma config CPD = OFF        // Data EEPROM Code Protection bit (Data EEPROM not code-protected)

// CONFIG6L
#pragma config WRT0 = OFF       // Write Protection bit (Block 0 (000800-001FFFh) not write-protected)
#pragma config WRT1 = OFF       // Write Protection bit (Block 1 (002000-003FFFh) not write-protected)
#pragma config WRT2 = OFF       // Write Protection bit (Block 2 (004000-005FFFh) not write-protected)
#pragma config WRT3 = OFF       // Write Protection bit (Block 3 (006000-007FFFh) not write-protected)

// CONFIG6H
#pragma config WRTC = OFF       // Configuration Register Write Protection bit (Configuration registers (300000-3000FFh) not write-protected)
#pragma config WRTB = OFF       // Boot Block Write Protection bit (Boot block (000000-0007FFh) not write-protected)
#pragma config WRTD = OFF       // Data EEPROM Write Protection bit (Data EEPROM not write-protected)

// CONFIG7L
#pragma config EBTR0 = OFF      // Table Read Protection bit (Block 0 (000800-001FFFh) not protected from table reads executed in other blocks)
#pragma config EBTR1 = OFF      // Table Read Protection bit (Block 1 (002000-003FFFh) not protected from table reads executed in other blocks)
#pragma config EBTR2 = OFF      // Table Read Protection bit (Block 2 (004000-005FFFh) not protected from table reads executed in other blocks)
#pragma config EBTR3 = OFF      // Table Read Protection bit (Block 3 (006000-007FFFh) not protected from table reads executed in other blocks)

// CONFIG7H
#pragma config EBTRB = OFF      // Boot Block Table Read Protection bit (Boot block (000000-0007FFh) not protected from table reads executed in other blocks)



#include "setting.h"

void SYSTEM_Initialize(void)
{
    PIN_MANAGER_Initialize();
    OSCILLATOR_Initialize(); //default 1Mhz
    TMR2_Initialize();
//    TMR1_Initialize();
//    TMR0_Initialize();
    INTERRUPT_Initialize();
    UART_Initialize();
   // CCP1_Initialize();
    ADC_Initialize();
    //SevenSegment_Initialize();
    //Servo_StartContinuous();
}

void OSCILLATOR_Initialize(void)
{
    IRCF2 = 1; // default setting 4M Hz
    IRCF1 = 1;
    IRCF0 = 0;

    // RCON = 0x0000;
}

void PIN_MANAGER_Initialize(void)
{
    LED1_SetDigitalOutput();
    LED2_SetDigitalOutput();
    LED3_SetDigitalOutput();
    LED1_SetLow();
    LED2_SetHigh();
    LED3_SetLow();
    
    BTN1_SetDigitalInput();
    BTN2_SetDigitalInput();
}
/*
void TMR1_Initialize(void){
    T1CON = 0x31;        // Prescaler 1:8, ??????? (Fosc/4)
    T1CONbits.TMR1CS = 0;
    TMR1H = 0x3C;        // ????? 1ms
    TMR1L = 0xB0;
    PIR1bits.TMR1IF = 0; // ??????
    PIE1bits.TMR1IE = 1; // ?? TIMER1 ??
    T1CONbits.TMR1ON = 1; // ?? TIMER1
}
*/
void TMR2_Initialize(void) {
    T2CON = 0x07;         // Prescaler = 1:16
    PR2 = 124;            // ?? PWM ???? 50Hz (20ms)
    TMR2 = 0;             // ?? TIMER2
    T2CONbits.TMR2ON = 1; // ?? TIMER2
}

void SevenSegment_Initialize(void) {
    TRISC = 0x00;       
    TRISBbits.TRISB2 = 0;  
    TRISBbits.TRISB3 = 0; 
    LATC = 0x00;  
    LATBbits.LATB2 = 0; 
    LATBbits.LATB3 = 0; 
}