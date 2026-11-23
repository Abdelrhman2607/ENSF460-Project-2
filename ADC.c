#include <p24F16KA101.h>
#include <xc.h>

#include "ADC.h"

volatile uint8_t AD1Flag = 0;

void ADC_init(){
    AD1CON1bits.ADSIDL = 0; //Continue operating in Idle Mode
    AD1CON1bits.FORM = 0b00; // Output format is an integer
    AD1CON1bits.SSRC = 0b111; // End sampling and start conversion automatically based on internal timer
    AD1CON1bits.ASAM = 0; // SAMP bit needs to be set manually

    AD1CON2bits.VCFG = 0b000; // Set V+ ref to Vdd and V- ref to Vss (GND)
    AD1CON2bits.ALTS = 0; // Only use inputs from mux A (ignore mux B)
    AD1CON2bits.BUFM = 0; // ADCBUFx registers are set as one 16-word buffer
    AD1CON2bits.CSCNA = 0; // Do not scan other inputs
    // scanning means to cycle through the other analog ports on every check, not needed for only one port
    // scan cycling is managed through the CSSL register
    
    // Input voltage to be measured = CH0SX - CH0NX
    AD1CHSbits.CH0NA = 0; // input V- is Vss (GND)
    AD1CHSbits.CH0SA = 0b1100; // input V+ is AN12 (pin 15)
    
    IEC0bits.AD1IE = 1; // Enable ADC interrupts
    IPC3bits.AD1IP = 4; // Set ADC interrupt priority (default is 4)
    AD1CON2bits.SMPI = 0b0000; // Interrupt will trigger after every single sampling and conversion sequence
            
    AD1CON3bits.ADRC = 0b0; // Use system clock
    AD1CON3bits.ADCS = 10; // Set TAD (the ADC clock period) (TAD = TCY * (ADCS + 1))
    AD1CON3bits.SAMC = 15; // Sampling time = SAMC * TAD
    
    AD1PCFGbits.PCFG4 = 0; // Set pin 7 (RA2) as Analog
}

uint16_t do_ADC(void){
    uint16_t ADCvalue;
    
    AD1CON1bits.ADON = 1; // Turn on ADC module
    AD1CON1bits.SAMP = 1; // Start sampling the input voltage
    
    // Wait for conversion to be done
    while(!AD1Flag){
        Idle();
    }

    AD1Flag = 0;
    ADCvalue = ADC1BUF0; // Copy conversion value from buffer
    
    AD1CON1bits.SAMP = 0; // Stop sampling the input voltage (technically unnecessary since SSRC is 111)
    AD1CON1bits.ADON = 0; // Turn off ADC module
    
    return ADCvalue;
}

void __attribute__((interrupt, no_auto_psv)) _ADC1Interrupt(void)
{
    // Clear the ADC1 Interrupt Flag
    IFS0bits.AD1IF = 0; 
    AD1Flag = 1;
}
