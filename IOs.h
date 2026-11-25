/* 
 * File:   IOs.h
 * Author: Abdelrahman ElSayed, Maxime Boucher, Simon Ryabinkin
 *
 * Created on October 23, 2026, 8:50 AM
 */

#ifndef IOS_H
#define	IOS_H

#ifdef	__cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <xc.h>

typedef enum {
	NO_BUTTON_EVENT,
	PB1_RELEASE_EVENT,
	PB1_LONG_RELEASE_EVENT,
	PB2_RELEASE_EVENT,
	PB3_RELEASE_EVENT
} ButtonEvent;

extern volatile uint8_t PB1state;
extern volatile uint8_t PB2state;
extern volatile uint8_t PB3state;
extern volatile ButtonEvent button_event;

void IO_init(void);

void __attribute__((interrupt, no_auto_psv)) _CNInterrupt(void);

#ifdef	__cplusplus
}
#endif

#endif	/* IOS_H */

