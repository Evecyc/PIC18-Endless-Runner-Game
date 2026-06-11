#include <xc.h>
#define _XTAL_FREQ 4000000

/*
void CCP1_Initialize() {
    TRISCbits.TRISC2=0;	// RC2 pin is output.
    CCP1CON=9;		// Compare mode, initialize CCP1 pin high, clear output on compare match
    PIR1bits.CCP1IF=0;
    IPR1bits.CCP1IP = 1;
}
*/
void CCP1_Initialize(void) {
    CCP1CON = 0x0C;       // CCP1 ??? PWM ??
    CCPR1L = 0x09;        // ????? (~1.5ms???????)
    CCP1CONbits.DC1B = 0b00;
    TRISCbits.TRISC2 = 0; // ?? RC2 ???
    LATCbits.LATC2 = 0;   // ?????
}

void Servo_StartContinuous(void) {
    CCPR1L = 0xa0;         // ?????? ~2ms (???????)
    CCP1CONbits.DC1B = 0b00;
}

void Servo_SetSpeed(unsigned int speed) {
    // speed: 1000 (1ms) ~ 2000 (2ms) ????
    unsigned int duty = (speed * (_XTAL_FREQ / 4000)) / 16; // ??????
    CCPR1L = duty >> 2;                  // ? 8 ?
    CCP1CONbits.DC1B = duty & 0x03;     // ? 2 ?
}
