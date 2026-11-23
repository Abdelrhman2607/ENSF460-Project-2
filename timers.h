/* 
 * File:   TimeDelay.h
 * Author: Abdelrahman ElSayed, Maxime Boucher, Simon Ryabinkin
 *
 * Created on October 23, 2026, 8:50 AM
 */

#ifndef TIMERS_H
#define	TIMERS_H

#ifdef	__cplusplus
extern "C" {
#endif

#include <xc.h>

void timer1_init();
void timer2_init();
void timer3_init();
void timers_init();

void start_timer(uint16_t timer_number, uint32_t time_ms, uint16_t reset);
void stop_timer(uint16_t timer_number, uint16_t reset);

// blocking delay
void delay_ms(uint16_t timer_number, uint32_t time_ms);

#ifdef	__cplusplus
}
#endif

#endif	/* TIMEDELAY_H */

