#include <xc.h>
#include "runner.h"
#include "setting_hardaware/setting.h"

void setTrack(){
    // INT0 (go right)
    if (INTCONbits.INT0IF == 1) {
        INTCONbits.INT0IF = 0;
        if (LATDbits.LATD0 == 1)   // track1 -> track2
            track = 2;
        else if (LATDbits.LATD1 == 1)  // track2 -> track3
            track = 3;
        else        // stay track3
            track = 3;
    }
    
    // INT1 (go left)
    if (INTCON3bits.INT1IF == 1) {
        INTCON3bits.INT1IF = 0;
        if (LATDbits.LATD2 == 1)  // track3 -> track2
            track = 2;
        else if (LATDbits.LATD1 == 1)   // track2 -> track1
            track = 1;
        else        // stay track1
            track = 1;
    }
}

void showPosition(){
    if (track == 1){
        LED1_SetHigh();
        LED2_SetLow();
        LED3_SetLow();
    }
    else if (track == 2){
        LED1_SetLow();
        LED2_SetHigh();
        LED3_SetLow();        
    }
    else {
        LED1_SetLow();
        LED2_SetLow();
        LED3_SetHigh();        
    }
}