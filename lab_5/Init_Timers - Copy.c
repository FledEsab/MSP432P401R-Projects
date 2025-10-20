// Init_Timers.c
// Runs on MSP432
// Provide functions that initialize Timers 
// Prof. Christman
// 6/28/2023

/* These functions will be used for labs 3-8 in CPET253

There is an initialization function for each instantiation of TimerA;
TimerA0, TimerA1, TimerA2, TimerA3

*/

#include "msp.h"


// ------------TimerA0_Init------------
// Before initializing the timer, do the calculations:
//      Elapsed Time = clock counts * (N/Clock Frequency)
//      clock counts cannot exceed 65,535
//      N is the clock scaler

// Input: none
// Output: none
void TimerA0_Init(void){//used for the motors
TA0CTL |= 0x0200; TA0CTL &= ~0x0100;    //smclk 12mhz
TA0CTL |= 0x0030; TA0CTL &= ~0x0020;  //choose clock divider
TA0CCR0 = 59999; //sets period for 10ms

TA0CCTL3 |= 0b11100000;//7-5 output mode 7
TA0CCTL4 |= 0b11100000;//7-5 output mode 7


      // In the TA0CTL register:
  // 	Disable timer for initialization
  // 	Choose a clock source
  // 	Select a clock scaler if needed
  //    Enable overflow interrupt if needed
  // In the TA0EX0 register:
  //    Select a second clock scaler if needed
  // For EACH CCRn being used, in the TA0CCTLn register
  // 	set the PWM outmode if needed
  //    Enable the CCRn match interrupt if needed
  // For PWM, Load TA0CCR0 with clock
  //	counts for desired period
}

// ------------TimerA1_Init------------
// Before initializing the timer, do the calculations:
//      Elapsed Time = clock counts * (N/Clock Frequency)
//      clock counts cannot exceed 65,535
//      N is the clock scaler
// Input: none
// Output: none
void TimerA1_Init(void) {  // For servo PWM
    TA1CTL &= ~(BIT5 | BIT4);
            TA1CTL |= 0x0200; TA1CTL &= ~0x0100;    //smclk 12mhz
            TA1CTL |= 0x0080; TA1CTL &= ~0x0040;  //choose clock divider
            TA1CCR0 = 59999; //sets period for 20ms
            TA1CCTL4 |= OUTMOD_7; //7-5 output mode 7 0b11100000
}

void TimerA2_Init(void) {  // For ultrasonic measurement

    TA2CTL = 0;                   // Stop timer (MC = 00), reset everything
        TA2CTL |= TASSEL_2 | ID_3;     // Use SMCLK (12 MHz), divide by 8 (1.5 MHz clock)
        TA2CTL |= MC_2;                // Set to continuous mode (MC = 10)
        TA2R = 0;                      // Reset the counter

}

// ------------TimerA3_Init------------
// Before initializing the timer, do the calculations:
//      Elapsed Time = clock counts * (N/Clock Frequency)
//      clock counts cannot exceed 65,535
//      N is the clock scaler

// Input: none
// Output: none
/*void TimerA3_Init(void){
    TA3CTL |= 0x0200; TA3CTL &= ~0x0100;    //smclk 12mhz
    TA3CTL |= 0x0030; TA3CTL &= ~0x0020;  //choose clock divider
    TA3CCR3 = 59999; //sets period for 20ms

    TA3CCTL3 |= 0b11100000; //7-5 output mode 7





    // In the TA3CTL register:
  // 	Disable timer for initialization
  // 	Choose a clock source
  // 	Select a clock scaler if needed
  //    Enable overflow interrupt if needed
  // In the TA3EX0 register:
  //    Select a second clock scaler if needed
  // For EACH CCRn being used, in the TA3CCTLn register
  // 	set the PWM outmode if needed
  //    Enable the CCRn match interrupt if needed
  // For PWM, Load TA3CCR0 with clock
  //	counts for desired period
}
*/
