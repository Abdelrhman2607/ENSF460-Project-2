#include "IOs.h"
#include "UART2.h"
#include "definitions.h"

extern volatile uint8_t TMR2flag;

volatile uint8_t PBstate_stable = 1;

volatile uint8_t PB1state = 0;
volatile uint8_t PB2state = 0;
volatile uint8_t PB3state = 0;
volatile ButtonEvent button_event = NO_BUTTON_EVENT;

volatile uint8_t PB1_long_press_counter = 0;
volatile uint8_t PB1_long_press_detected = 0;

#define PB1_LONG_PRESS_INTERVALS 75


void IO_init() {
    TRISBbits.TRISB9 = 0; // Set RB9 as output (LED1)
    TRISAbits.TRISA6 = 0; // Set RA6 as output (LED2)

    TRISBbits.TRISB12 = 1; // Set RB12 as input (Pin 15 AN12 Analog input)

    IEC1bits.CNIE = 1; // Enable CN interrupts
    IFS1bits.CNIF = 0; // Clear pending interrupt flag

    TRISBbits.TRISB7 = 1; // Set RB7 as input (PB1)
    CNPU2bits.CN23PUE = 1; // Enable button pull up
    CNEN2bits.CN23IE = 1; // enable button interrupts

    TRISBbits.TRISB4 = 1; // Set RB4 as input (PB2)
    CNPU1bits.CN1PUE = 1; // Enable button pull up
    CNEN1bits.CN1IE = 1; // enable button interrupts

    TRISAbits.TRISA4 = 1; // Set RA4 as input (PB3)
    CNPU1bits.CN0PUE = 1; // Enable button pull up
    CNEN1bits.CN0IE = 1; // enable button interrupts
}

void __attribute__((interrupt, no_auto_psv)) _CNInterrupt(void){
    IFS1bits.CNIF = 0;

    // Restart the debounce interval whenever a button pin changes.
    TMR2 = 0;
    T2CONbits.TON = 1;
    
    if (PBstate_stable){
        PBstate_stable = 0;
    }
    
}

// Timer 2 interrupt service routine (ISR) (debouncing)
void __attribute__((interrupt, no_auto_psv)) _T2Interrupt(void){
    IFS0bits.T2IF=0; //Clear timer 2 interrupt flag
    T2CONbits.TON=0; // stop the timer
    TMR2flag = 1; // Timer 2 interrupt has gone off
    TMR2flag = 0; // Timer2flag is redundant
    
    // if timer2 goes off when the state is unstable, then debouncing is done
    if (!PBstate_stable){
        PBstate_stable = 1;
        
        uint8_t new_PB1state = BTN1;
        uint8_t new_PB2state = BTN2;
        uint8_t new_PB3state = BTN3;
        uint8_t PB1_just_pressed = new_PB1state && !PB1state;
        uint8_t PB1_just_released = PB1state && !new_PB1state;

        if (PB1_just_pressed){
            PB1_long_press_counter = 0;
            PB1_long_press_detected = 0;
        }

        // Generate events on release; PB1's hold history selects short or long.
        if (button_event == NO_BUTTON_EVENT){
            if (PB1_just_released){
                button_event = PB1_long_press_detected
                        ? PB1_LONG_RELEASE_EVENT : PB1_RELEASE_EVENT;
            }
            else if (PB2state && !new_PB2state){
                button_event = PB2_RELEASE_EVENT;
            }
            else if (PB3state && !new_PB3state){
                button_event = PB3_RELEASE_EVENT;
            }
        }

        PB1state = new_PB1state;
        PB2state = new_PB2state;
        PB3state = new_PB3state;

        if (PB1_just_released){
            PB1_long_press_counter = 0;
            PB1_long_press_detected = 0;
        }

        // Start periodic timing only while PB1 remains held and is not long yet.
        if (PB1state && !PB1_long_press_detected){
            TMR2 = 0;
            T2CONbits.TON = 1;
        }
    }

    // Stable timeouts count 40 ms intervals toward PB1's long-press threshold.
    else if (PB1state && !PB1_long_press_detected){
        if (PB1_long_press_counter < PB1_LONG_PRESS_INTERVALS){
            PB1_long_press_counter++;
        }

        if (PB1_long_press_counter >= PB1_LONG_PRESS_INTERVALS){
            PB1_long_press_detected = 1;
        }

        if (!PB1_long_press_detected){
            TMR2 = 0;
            T2CONbits.TON = 1;
        }
    }
}