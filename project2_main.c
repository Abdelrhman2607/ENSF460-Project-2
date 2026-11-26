/*
 * File:   project2_main.c
 * Author: Abdelrahman ElSayed, Maxime Boucher, Simon Ryabinkin
 *
 * Created on: Created on November 18, 2026, 10:46 PM
 */

// FBS
#pragma config BWRP = OFF // Table Write Protect Boot (Boot segment may be written)
#pragma config BSS = OFF // Boot segment Protect (No boot program Flash segment)

// FGS
#pragma config GWRP =                                                                              \
    OFF // General Segment Code Flash Write Protection bit (General segment may be written)
#pragma config GCP = OFF // General Segment Code Flash Code Protection bit (No protection)

// FOSCSEL
#pragma config FNOSC = FRC // Oscillator Select (Fast RC oscillator (FRC))
#pragma config IESO = OFF // Internal External Switch Over bit (Internal External Switchover mode
                          // disabled (Two-Speed Start-up disabled))

// FOSC
#pragma config POSCMOD = NONE // Primary Oscillator Configuration bits (Primary oscillator disabled)
#pragma config OSCIOFNC =                                                                          \
    ON // CLKO Enable Configuration bit (CLKO output disabled; pin functions as port I/O)
#pragma config POSCFREQ = HS // Primary Oscillator Frequency Range Configuration bits (Primary
                             // oscillator/external clock input frequency greater than 8 MHz)
#pragma config SOSCSEL = SOSCHP // SOSC Power Selection Configuration bits (Secondary oscillator
                                // configured for high-power operation)
#pragma config FCKSM = CSECMD // Clock Switching and Monitor Selection (Clock switching is enabled,
                              // Fail-Safe Clock Monitor is disabled)

// FWDT
#pragma config WDTPS = PS32768 // Watchdog Timer Postscale Select bits (1:32,768)
#pragma config FWPSA = PR128 // WDT Prescaler (WDT prescaler ratio of 1:128)
#pragma config WINDIS =                                                                            \
    OFF // Windowed Watchdog Timer Disable bit (Standard WDT selected; windowed WDT disabled)
#pragma config FWDTEN =                                                                            \
    OFF // Watchdog Timer Enable bit (WDT disabled (control is placed on the SWDTEN bit))

// FPOR
#pragma config BOREN =                                                                             \
    BOR3 // Brown-out Reset Enable bits (Brown-out Reset enabled in hardware; SBOREN bit disabled)
#pragma config PWRTEN = ON // Power-up Timer Enable bit (PWRT enabled)
#pragma config I2C1SEL = PRI // Alternate I2C1 Pin Mapping bit (Default location for SCL1/SDA1 pins)
#pragma config BORV =                                                                              \
    V18 // Brown-out Reset Voltage bits (Brown-out Reset set to lowest voltage (1.8V))
#pragma config MCLRE = ON // MCLR Pin Enable bit (MCLR pin enabled; RA5 input pin disabled)

// FICD
#pragma config ICS = PGx2 // ICD Pin Placement Select bits (PGC2/PGD2 are used for programming and
                          // debugging the device)

// FDS
#pragma config DSWDTPS =                                                                           \
    DSWDTPSF // Deep Sleep Watchdog Timer Postscale Select bits (1:2,147,483,648 (25.7 Days))
#pragma config DSWDTOSC =                                                                          \
    LPRC // DSWDT Reference Clock Select bit (DSWDT uses LPRC as reference clock)
#pragma config RTCOSC = SOSC // RTCC Reference Clock Select bit (RTCC uses SOSC as reference clock)
#pragma config DSBOREN =                                                                           \
    ON // Deep Sleep Zero-Power BOR Enable bit (Deep Sleep BOR enabled in Deep Sleep)
#pragma config DSWDTEN = ON // Deep Sleep Watchdog Timer Enable bit (DSWDT enabled)

// #pragma config statements should precede project file includes.

#include "ADC.h"
#include "IOs.h"
#include "PWM.h"
#include "UART2.h"
#include "clkChange.h"
#include "definitions.h"
#include "timers.h"
#include <p24F16KA101.h>
#include <xc.h>
/**
 * You might find it useful to add your own #defines to improve readability here
 */

extern volatile uint8_t TMR3flag;

extern volatile uint8_t PWM_LED_num;

// program states
volatile uint8_t prog_mode = 0; // program mode (ON or OFF)
volatile uint8_t current_brightness = 0;
volatile uint8_t blinking_on = 0;
volatile uint8_t UART_on = 0;

volatile uint8_t UART_minute_counter = 0;
volatile uint8_t UART_counting = 0;
volatile uint8_t UART_timeout_pending = 0;

// Tracks whether the current 500 ms blink phase is on or off.
volatile uint8_t blink_phase_on = 1;

volatile uint16_t potentiometer_value = 0;
volatile uint16_t potentiometer_duty_cycle = 0;

int main(void) {
    newClk(500);
    InitUART2(); // Initialize UART2 module and turn it on
    timers_init();
    IO_init();
    ADC_init();

    set_PWM(1, 0);

    while(1) {

        ButtonEvent current_event = button_event;
        button_event = NO_BUTTON_EVENT;

        switch (current_event){
            case PB1_RELEASE_EVENT:
                Disp2String("PB1_RELEASE_EVENT\r\n");

                // toggle between program mode ON and OFF
                prog_mode = !prog_mode;
                if (prog_mode == 0) {
                    current_brightness = blinking_on ? 100 : 0;
                }

                break;

            case PB1_LONG_RELEASE_EVENT:
                Disp2String("PB1_LONG_RELEASE_EVENT\r\n");

                // switch active LED
                if (prog_mode == 1){
                    set_PWM_LED(PWM_LED_num == 1 ? 2 : 1);
                    switch (PWM_LED_num)
                    {
                    case 1:
                        LED2 = 0;
                        break;
                    case 2:
                        LED1 = 0;
                        break;
                    
                    default:
                        break;
                    }
                }
                break;

            case PB2_RELEASE_EVENT:
                Disp2String("PB2_RELEASE_EVENT\r\n");

                // toggle blinking
                blinking_on = !blinking_on;
                if (blinking_on) {
                    blink_phase_on = 1;
                }

                // Mode OFF uses only 0% or 100% brightness.
                if (prog_mode == 0){
                    current_brightness = blinking_on ? 100 : 0;
                }

                break;

            case PB3_RELEASE_EVENT:
                Disp2String("PB3_RELEASE_EVENT\r\n");

                // turn UART on/off
                if (prog_mode == 1){
                    UART_on = !UART_on;

                    if (UART_on){
                        Disp2String("UART Start\r\n");
                        UART_counting = 1;
                    }
                    else if (!UART_on){
                        Disp2String("UART Stop\r\n");
                        UART_counting = 0;
                    }

                UART_minute_counter = 0;
                }
                
                break;

            case NO_BUTTON_EVENT:
                // mode OFF: 
                if (prog_mode == 0){
                    UART_on = 0;
                    UART_counting = 0;
                    UART_minute_counter = 0;
                }

                // mode ON
                else if (prog_mode == 1){
                    potentiometer_value = do_ADC();
                    potentiometer_duty_cycle = ((uint16_t)potentiometer_value * 100UL) / 1023UL;
                    current_brightness = potentiometer_duty_cycle;
                }
                
            default:
                break;

        }

        uint8_t output_brightness = current_brightness;
        if (blinking_on || UART_counting) {
            // Timer 3 repeats every 500 ms; consume its event for blink phase changes.
            if (TMR3flag) {
                TMR3flag = 0;
                if (blinking_on){
                    blink_phase_on = !blink_phase_on;
                }
            } else if (!T3CONbits.TON) {
                start_timer(3, 500, 1);
            }
            output_brightness = blinking_on && !blink_phase_on ? 0 : current_brightness;
            set_PWM_brightness(output_brightness);

        } else {
            stop_timer(3, 1);
            TMR3flag = 0;
            blink_phase_on = 1;
            set_PWM_brightness(current_brightness);
        }

        if (UART_timeout_pending) {
            UART_timeout_pending = 0;
            Disp2String("UART Stop\r\n");
        }

        if (UART_on){
            Disp2Dec(potentiometer_value);
            XmitUART2(',', 1);
            Disp2Dec(output_brightness);
            Disp2String("\r\n");
        }

        // If something broke, this Idle() a likely culprit, it also affects the ADC sampling rate
        Idle();
    }

    return 0;
}

// Timer 3 interrupt service routine (ISR) (Blinking and UART minute) 
void __attribute__((interrupt, no_auto_psv)) _T3Interrupt(void){
    IFS0bits.T3IF=0; //Clear timer 3 interrupt flag
    TMR3flag = 1; // Timer 3 interrupt has gone off
    if (UART_counting){
        UART_minute_counter++;
        if (UART_minute_counter >= 120) {
            UART_on = 0;
            UART_counting = 0;
            UART_minute_counter = 0;
            UART_timeout_pending = 1;
        }
    }
}