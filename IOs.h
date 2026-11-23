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

#include <xc.h>

void IO_init(void);

void __attribute__((interrupt, no_auto_psv)) _CNInterrupt(void);

#ifdef	__cplusplus
}
#endif

#endif	/* IOS_H */

