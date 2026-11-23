#include "timers.h"
#include "definitions.h"

void timer1_init(){
    // T1CON config
    T1CONbits.TCKPS = 2; // set prescaler
    T1CONbits.TCS = 0; // use internal clock (timer clock source)
    // T1CONbits.TGATE = 0; (ignored when TCS is zero)
    T1CONbits.TSIDL = 0; //( 0 -> continue operating when in Idle mode)
    
    // Timer 1 interrupt config
    IPC0bits.T1IP = 2; //7 is highest and 1 is lowest. (set timer interrupt priority to 2, default is 4)
    IFS0bits.T1IF = 0;
    IEC0bits.T1IE = 1; //enable timer interrupt
}

void timer2_init(){
    // T2CON config
    T2CONbits.T32 = 0; // operate timer 2 as 16 bit timer
    T2CONbits.TCKPS = 2; // set prescaler
    T2CONbits.TCS = 0; // use internal clock (timer clock source)
    // T2CONbits.TGATE = 0; (ignored when TCS is zero)
    T2CONbits.TSIDL = 0; //( 0 -> continue operating when in Idle mode)
    
    // Timer 2 interrupt config
    IPC1bits.T2IP = 2; //7 is highest and 1 is lowest. (set timer interrupt priority to 2, default is 4)
    IFS0bits.T2IF = 0;
    IEC0bits.T2IE = 1; //enable timer interrupt
}

void timer3_init(){
    // T3CON config
    T3CONbits.TCKPS = 2; // set prescaler
    T3CONbits.TCS = 0; // use internal clock (timer clock source)
    // T2CONbits.TGATE = 0; (ignored when TCS is zero)
    T3CONbits.TSIDL = 0; //( 0 -> continue operating when in Idle mode)
    
    // Timer 3 interrupt config
    IPC2bits.T3IP = 2; //7 is highest and 1 is lowest. (set timer interrupt priority to 2, default is 4)
    IFS0bits.T3IF = 0; // clear interrupt flag
    IEC0bits.T3IE = 1; //enable timer interrupt
}

void timers_init(){
    timer1_init();
    timer2_init();
    timer3_init();
}

volatile uint8_t TMR1flag = 0;
volatile uint8_t TMR2flag = 0;
volatile uint8_t TMR3flag = 0;

void start_timer(uint16_t timer_number, uint32_t time_ms, uint16_t reset){
    switch(timer_number){
        case 1:
            TMR1flag = 0;
            PR1 = TIME_MS_TO_TICKS(time_ms);    // calculate ticks for the duration
            if (reset)
                TMR1 = 0;   // reset timer value
            T1CONbits.TON = 1;  // start the timer
            break;
            
        case 2:
            TMR2flag = 0;
            PR2 = TIME_MS_TO_TICKS(time_ms);    // calculate ticks for the duration
            if (reset)
                TMR2 = 0;   // reset timer value
            T2CONbits.TON = 1;  // start the timer
            break;
            
        case 3:
            TMR3flag = 0;
            PR3 = TIME_MS_TO_TICKS(time_ms);    // calculate ticks for the duration
            if (reset)
                TMR3 = 0;   // reset timer value
            T3CONbits.TON = 1;  // start the timer
            break;
            
        default:
            break;
    }
}

void stop_timer(uint16_t timer_number, uint16_t reset){
    switch(timer_number){
        case 1:
            T1CONbits.TON = 0;  // stop Timer
            if (reset)
                TMR1 = 0;   // reset timer value         
            break;

        case 2:
            T2CONbits.TON = 0;  // stop Timer
            if (reset)
                TMR2 = 0;   // reset timer value            
            break;

        case 3:
            T3CONbits.TON = 0;  // stop Timer
            if (reset)
                TMR3 = 0;   // reset timer value           
            break;

        default:
            break;
    }
}

void delay_ms(uint16_t timer_number, uint32_t time_ms){
    switch(timer_number){
        case 1:
            TMR1flag = 0; // reset interrupt flag
            start_timer(1, time_ms, 1);
            
            while(!TMR1flag){ // wait for the timer 2 interrupt specifically before stopping idle
                Idle(); // Idle is a built-in function to switch to idle mode and will stop when an interrupt is triggered?
            }
            break;
            
        case 2:
            TMR2flag = 0; // reset interrupt flag
            start_timer(2, time_ms, 1);
            
            while(!TMR2flag){ // wait for the timer 2 interrupt specifically before stopping idle
                Idle(); // Idle is a built-in function to switch to idle mode and will stop when an interrupt is triggered?
            }
            
            break;
            
        case 3:
            TMR3flag = 0; // reset interrupt flag
            start_timer(3, time_ms, 1);
            
            while(!TMR3flag){ // wait for the timer 2 interrupt specifically before stopping idle
                Idle(); // Idle is a built-in function to switch to idle mode and will stop when an interrupt is triggered?
            }
            
            break;
            
        default:
            break;
    }
}

// Timer 2 interrupt service routine (ISR)
void __attribute__((interrupt, no_auto_psv)) _T2Interrupt(void){
    IFS0bits.T2IF=0; //Clear timer 2 interrupt flag
    T2CONbits.TON=0; // stop the timer
    TMR2flag = 1; // Timer 2 interrupt has gone off
}

// Timer 3 interrupt service routine (ISR)
void __attribute__((interrupt, no_auto_psv)) _T3Interrupt(void){
    IFS0bits.T3IF=0; //Clear timer 3 interrupt flag
    T3CONbits.TON=0; // stop the timer
    TMR3flag = 1; // Timer 3 interrupt has gone off
}
