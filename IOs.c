#include "IOs.h"
#include "definitions.h"
#include "UART2.h"

volatile uint8_t prog_mode;

void IO_init(){
    TRISBbits.TRISB9 = 0; //Set RB9 as output (LED1)
    TRISAbits.TRISA6 = 0; //Set RA6 as output (LED2)
    
    TRISBbits.TRISB12 = 1; // Set RB12 as input (Pin 15 AN12 Analog input)
    
    IEC1bits.CNIE = 1; // Enable CN interrupts
    IFS1bits.CNIF = 0; // Clear pending interrupt flag

    TRISBbits.TRISB7 = 1;  //Set RB7 as input (PB1)
    CNPU2bits.CN23PUE = 1; // Enable button pull up
    CNEN2bits.CN23IE = 1;  // enable button interrupts
    
    TRISBbits.TRISB4 = 1;  //Set RB4 as input (PB2)
    CNPU1bits.CN1PUE = 1;  // Enable button pull up
    CNEN1bits.CN1IE = 1;  // enable button interrupts
    
    TRISAbits.TRISA4 = 1;  //Set RA4 as input (PB3)
    CNPU1bits.CN0PUE = 1;  // Enable button pull up
    CNEN1bits.CN0IE = 1;  // enable button interrupts
}

void __attribute__((interrupt, no_auto_psv)) _CNInterrupt(void){
    //Don't forget to clear the CN interrupt flag!
    IFS1bits.CNIF = 0;
    
    if (BTN1){
       prog_mode = !prog_mode; 
    }
    
}