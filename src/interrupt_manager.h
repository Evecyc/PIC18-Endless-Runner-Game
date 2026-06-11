#ifndef _INTERRUPT_MANAGER_H
#define _INTERRUPT_MANAGER_H
void INTERRUPT_Initialize(void);
void __interrupt(high_priority) Hi_ISR(void);
void displaySevenSegment(unsigned int value);

int counter = 60;

#endif