#include "definitions.h"
#include "timers.h"

extern volatile uint8_t TMR1flag;

int PWM_LED_num = 0;
volatile uint8_t PWM_LED_status = 0;

volatile uint16_t time_on_ms = 0;
volatile uint16_t time_off_ms = 0;

void set_PWM(int LED_num, int duty_cycle){
    set_PWM_LED(LED_num);
    set_PWM_brightness(duty_cycle);
    
    // start an initial timer to set off the logic for PWM
    // PWM logic will never start without a timer being manually set at the beginning
    PR1 = TIME_MS_TO_TICKS(PWM_PERIOD_MS);
    TMR1 = 0;   // reset timer value
    T1CONbits.TON = 1;  // start the timer
}

void set_PWM_LED(int LED_num){
    switch (LED_num){
        case 1:
            PWM_LED_num = 1;
            break;
        case 2:
            PWM_LED_num = 2;
            break;

        default:
            return;
    }
}

void set_PWM_brightness(int duty_cycle){
    // duty_cycle is an integer from 0 to 100
    time_on_ms = (uint16_t) ((duty_cycle/100.0 * PWM_PERIOD_MS));
    time_off_ms = (uint16_t) (PWM_PERIOD_MS - time_on_ms);

    return;
}

// Timer 1 interrupt service routine (ISR) (PWM)
void __attribute__((interrupt, no_auto_psv)) _T1Interrupt(void){
    IFS0bits.T1IF=0; //Clear timer 2 interrupt flag
    T1CONbits.TON=0; // stop the timer

    // TMR1flag still exists but is redundant now
    
    // PWM LED not set yet
    if (PWM_LED_num == 0)
        return;

    // duty cycle is 0 (solid off)
    else if (time_on_ms == 0)
    {
        switch (PWM_LED_num){
        case 1:
            LED1 = 0;
            break;
        case 2:
            LED2 = 0;
            break;
        }
        PR1 = TIME_MS_TO_TICKS(PWM_PERIOD_MS);
    }
    
    // duty cycle is 100 (solid on)
    else if (time_off_ms == 0)
    {
        switch (PWM_LED_num){
        case 1:
            LED1 = 1;
            break;
        case 2:
            LED2 = 1;
            break;
        }
        PR1 = TIME_MS_TO_TICKS(PWM_PERIOD_MS);
    }

    // if LED is in the high part of the pulse, then turn off
    else if (PWM_LED_status == 1){
        switch (PWM_LED_num){
        case 1:
            LED1 = 0;
            break;
        case 2:
            LED2 = 0;
            break;
        }
        PR1 = TIME_MS_TO_TICKS(time_off_ms);
    }

    // if LED is in the low part of the pulse, then turn on
    else{
        switch (PWM_LED_num){
        case 1:
            LED1 = 1;
            break;
        case 2:
            LED2 = 1;
            break;
        }
        PR1 = TIME_MS_TO_TICKS(time_on_ms);
    }

    PWM_LED_status = !PWM_LED_status;
    TMR1 = 0;   // reset timer value
    T1CONbits.TON = 1;  // start the timer

    return;
}


