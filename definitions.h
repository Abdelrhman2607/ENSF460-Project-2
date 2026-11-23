/* 
 * File:   definitions.h
 * Author: Abdelrahman ElSayed, Maxime Boucher, Simon Ryabinkin
 *
 * Created on October 23, 2026, 8:50 AM
 */

#ifndef DEFINITIONS_H
#define	DEFINITIONS_H

#ifdef	__cplusplus
extern "C" {
#endif

    
#define LED1 LATBbits.LATB9
#define LED2 LATAbits.LATA6
    
// invert all buttons to allow pull up, instead of having to wire pull down
#define BTN1 !(PORTBbits.RB7) 
#define BTN2 !(PORTBbits.RB4) 
#define BTN3 !(PORTAbits.RA4)

// timer shorthands
#define TMR_PRESCALER 64UL
#define CLK_FREQ 250UL
    
#define TIME_MS_TO_TICKS(time_ms) ((time_ms * CLK_FREQ / TMR_PRESCALER) - 1)
#define TICKS_TO_TIME_MS(ticks) ((ticks + 1) * TMR_PRESCALER / CLK_FREQ)     
    
// ANSI clear terminal code
#define ANSI_CLEAR "\x1b[2J\x1b[H"

#define PWM_PERIOD_MS 10.24 
#define PWM_FREQUENCY 97.65625

#ifdef	__cplusplus
}
#endif

#endif	/* DEFINITIONS_H */

