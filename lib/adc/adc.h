#ifndef ADC_H
#define ADC_H

#ifdef __cplusplus
extern "C" {
#endif

#include <Arduino.h>

uint16_t get_AD(uint8_t channel);

// -------- Funcion de inicializacion del conversor A/D --------- //
void initADC0(void);

uint16_t* get_AD_results_array(void);

void select_ADC_ch(uint8_t  channel);

void adc_start_convertion();

ISR(ADC_vect);

#ifdef __cplusplus
}
#endif


#endif