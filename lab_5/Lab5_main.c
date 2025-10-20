/****************************************************************************************
 Proccessing Implimentation: Ethan Saber
 Functions in this code:
     -Clock_Init48MHz() - function provided by TI to set system clock
     -Clock_Delay1ms(time) - built in function that delays time ms
     -Clock_Delay1us(time) - built in function that delays time us
     -Port2_Init();
     -Port3_Init();
     -Port5_Init();
     -Port6_Init();
     -Port9_Init();
     -TimerA0_Init();
     -TimerA2_Init();
     -TimerA3_Init();
     -Motor_Forward(volatile uint16_t rightDuty, volatile uint16_t leftDuty );
     -Motor_Backward(volatile uint16_t rightDuty, volatile uint16_t leftDuty );
     -Motor_Right(volatile uint16_t rightDuty, volatile uint16_t leftDuty );
     -Motor_Left(volatile uint16_t rightDuty, volatile uint16_t leftDuty );
     -Motor_Stop();

The state machine has 6 states; forward, turn right, turn left, backward, sweep right, sweep left
*******************************************************************************************/


#include "msp.h"
#include <msp432.h>
#include <stdint.h>
#include <stdbool.h>
#include "../inc/Clock.h"
#include "../inc/CortexM.h"
#include "../inc/motor.h"
#include "../inc/Init_Ports.h"
#include "../inc/Init_Timers.h"

#define TRIGGER 0x04
#define ECHO 0x08

#define microsecondsToClockCycles(a) ( (a) * 1.5 )       //assume 12Mhz clock divided by 8
#define clockCyclesToMicroseconds(a) ( (a) / 1.5 )       // 1.5 clock cycles = 1us

void Servo(uint16_t angle_count);
uint32_t pulseIn (void);




void ServoInit(void)  //This function initializes the servo to be centered (0 degrees)
{
    Servo(4500); //call Servo() function to center servo 20ms/1.5ms
    Clock_Delay1ms(1000);//delay here to give servo time to move - can use built in timer function
     TA1CTL &= ~(BIT5 | BIT4); //stop the timer
     return;
}
void Servo(uint16_t angle_count) // this function moves the servo.
//input: angle_count should be in terms of clock counts to create the 
//desired pulse width in the PWM signal (1-2 ms)
{


    TA1CCR4 = angle_count; //set high time for the input angle using angle_count
    TA1CCR0 = 59999; //sets period for 20ms
    TA1CTL |= 0x0010;//set timer for up mode also 0x0010
    TA1CTL &= ~(BIT5);
    return;
}
uint16_t distanceInCm(void) {  // this function measures and returns the distance to the nearest object
    uint16_t distance;

    P6OUT |= BIT2;             // drive trigger pin high
    Clock_Delay1us(10);        // wait 10 us - can use built-in timer function
    P6OUT &= ~BIT2;            // drive trigger pin low (corrected from P6IN)
    distance = (pulseIn() * 0.034) / 2;  // calculate distance using s=t * 0.034/2
    if(distance == 0){
        distance = 400;
    }     // if no echo (distance = 0), assume object is at farthest distance
    return distance;                     // return the distance
}

uint32_t pulseIn(void) {  // this function returns the width of the return pulse
    uint16_t width = 0;   // will be in clock counts
    uint16_t time = 0;    // the result of converting clock counts to microseconds
    uint16_t maxcount = 56999;  // max count for 38 ms (timeout)
    printf("Timer Count: %d\n", TA2R);
    TA2CTL |= BIT5;     // set timer for continuous mode (SMCLK)

    TA2R = 0;             // reset the count register
    while((P6IN & BIT3) == 0) {  // wait for the pulse to start (while Echo is low)
        printf("Echo time out\n");
        if(TA2R >= maxcount) {   // if count is greater than maxcount return 0 (corrected from TA1R)
            TA2CTL &= ~(BIT5 | BIT4);
            return 0;
        }
    }
    TA2R = 0; // reset the count register

    while(P6IN & BIT3) {  // wait for the pulse to finish (while Echo is high)
        width = TA2R;
        if(width > maxcount) {  // if count is greater than maxcount return 0
            TA2CTL &= ~(BIT5 | BIT4); //stops timer

            return 0;
        }
    }
    width = TA2R;         // read the count (width of the return pulse)
    TA2CTL &= ~(BIT5 | BIT4); // stop the timer
    time = clockCyclesToMicroseconds(width); // convert the reading to microseconds
    return time;          // return the microsecond reading - corrected to return time instead of width
}


/*void testTrigger(void) {
        while (1) {
            P6OUT |= BIT2;   // Trigger HIGH
            Clock_Delay1us(10);  // 10µs pulse
            P6OUT &= ~BIT2;  // Trigger LOW
            printf("Trigger Sent!\n");
            Clock_Delay1ms(500); // Delay to prevent spam
        }
    }
*/



enum States {FORWARD, BACKWARD, STOPPED, SWEEP_RIGHT, SWEEP_LEFT, TURN_RIGHT, TURN_LEFT} state, prevState;

void main(void) {
    uint16_t distance, right_wall, left_wall;

    WDT_A->CTL = WDT_A_CTL_PW | WDT_A_CTL_HOLD;  // stop watchdog timer
    Clock_Init48MHz();                           // makes bus clock 48 MHz
    Port2_Init();                                // Initialize ports
    Port3_Init();
    Port5_Init();
    Port6_Init();
    Port7_Init();
    TimerA0_Init();                              // call all the timer initialization functions (motors)
    TimerA1_Init();                              // servo
    TimerA2_Init();                              // ultrasonic (replaced TimerA3_Init)

    ServoInit();                                 // center the servo using the ServoInit() function





     state = FORWARD;          // start in FORWARD state
     prevState = !FORWARD;     // used to know when the state has changed
    uint16_t stateTimer = 0;              // used to stay in a state
    bool isNewState;                      // true when the state has switched

    while(1) {
        isNewState = (state != prevState);
        prevState = state;
        switch (state) {  // copy from Lab 4 and edit for Lab 5
            case FORWARD:
                if(isNewState) {
                    Motor_Forward(14999, 14999);
                }
                distance = distanceInCm();
                if(distance <= 15) {  // Using 20cm as minimum distance
                    state = BACKWARD;
                }
                break;
            case BACKWARD:
                if(isNewState) {
                    Motor_Backward(14999, 14999);
                    stateTimer = 0;
                }
                if(stateTimer >= 30) {  // 500ms at 20ms/loop
                    state = STOPPED;
                }
                stateTimer++;
                break;
            case STOPPED:
                if(isNewState) {
                    Motor_Stop();
                    stateTimer = 0;
                }
                if(stateTimer >= 80) {  // 200ms
                    state = SWEEP_RIGHT;
                }
                stateTimer++;
                break;
            case SWEEP_RIGHT:
                if(isNewState) {
                    Servo(7000);  // 2ms pulse for 90° right
                    stateTimer = 0;
                }
                if(stateTimer >= 20) {  // Wait 1s for servo
                    right_wall = distanceInCm();
                    state = SWEEP_LEFT;
                }
                stateTimer++;
                break;
            case SWEEP_LEFT:
                if(isNewState) {
                    Servo(2000);  // 1ms pulse for 90° left
                    stateTimer = 0;
                }
                if(stateTimer >= 20) {  // Wait 1s for servo
                    left_wall = distanceInCm();
                    Servo(4500);  // Return to center
                    state = (right_wall > left_wall) ? TURN_RIGHT : TURN_LEFT;
                }
                stateTimer++;
                break;
            case TURN_RIGHT:
                if(isNewState) {
                    Motor_Right(14999, 14999);
                    stateTimer = 0;
                }
                if(stateTimer >= 55) {  // 500ms turn )
                    state = FORWARD;
                }
                stateTimer++;
                break;
            case TURN_LEFT:
                if(isNewState) {
                    Motor_Left(14999, 14999);
                    stateTimer = 0;
                }
                if(stateTimer >= 55) {  // 500ms turn
                    state = FORWARD;
                }
                stateTimer++;
                break;
        }
        Clock_Delay1ms(20);
    }
}
