#ifndef _CCP1_H
#define	_CCP1_H

#include <xc.h> // include processor files - each processor file is guarded.  

void CCP1_Initialize();
void Servo_StartContinuous(void);
void Servo_SetSpeed(unsigned int speed);

#endif	

