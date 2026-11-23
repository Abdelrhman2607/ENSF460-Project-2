/* 
 * File:   PWM.h
 * Author: Abdelrahman ElSayed, Maxime Boucher, Simon Ryabinkin
 *
 * Created on November 20, 2026, 3:27 AM
 */

#ifndef PWM_H
#define	PWM_H

#ifdef	__cplusplus
extern "C" {
#endif

void set_PWM(int LED_num, int duty_cycle);
    
void set_PWM_LED(int LED_num);

void set_PWM_brightness(int duty_cycle);


#ifdef	__cplusplus
}
#endif

#endif	/* PWM_H */

