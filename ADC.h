/*
 * File:   ADC.h
 * Author: Abdelrahman ElSayed, Maxime Boucher, Simon Ryabinkin
 *
 * Created on November 1, 2026, 11:14 PM
 */

#ifndef ADC_H
#define ADC_H

#ifdef __cplusplus
extern "C" {
#endif

#include <xc.h>

void ADC_init();

uint16_t do_ADC();

#ifdef __cplusplus
}
#endif

#endif /* ADC_H */
