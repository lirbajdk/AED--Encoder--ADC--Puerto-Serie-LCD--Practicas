#include <Arduino.h>
#include "dispa.h"



/*********************************************************************************************************
 ****------Distribución-----    (solo por orden, claramente no es necesario siempre y cuando sehaga bien)
      - Chanel 1 (nro 0): BOTONES, placa de montaje
      - Chanel 2 (nro 1): Encoder pin 1
      - Chanel 3 (nro 2): Encoder pin 2
      - Chanel 4 (nro 3): Encoder Eje
      - Chanel 5 (nro 4): Potenciometro 
      - Chanel 6 (nro 5): 
      - Chanel 7 (nro 6): 
*********************************************************************************************************/   
#define ADC_ACTIVE_CHANNELS 3

uint16_t valorAdc[ADC_ACTIVE_CHANNELS];

uint16_t get_AD(uint8_t channel)
{
  return valorAdc[channel];
}

uint16_t *get_AD_results_array(void) //hace lo mismo que arriba pero jjijij
{
  return valorAdc;
}

// uint16_t* adc_datas = get_AD_results_array();
// if(adc_datas[1]==0){
// }

void adc_start_convertion()
{
  ADCSRA |= (1 << ADSC);
}

// -------- Funcion de inicializacion del conversor A/D --------- //
void initADC0(void)
{
  /* usamos como referencia el valor de AVCC */
  ADMUX |= (1 << REFS0);
  ADMUX |= (1 << MUX0);
  /* ADC clock prescaler 16MHz/128 = 125KHz */
  ADCSRA |= (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
  /* Habilito las interrupciones del conversor AD con ADIE y fijo el modo "one shoot" con ADATE*/
  ADCSRA |= (1 << ADIE) | (0 << ADATE);
  /* Habillitamos el ADC */
  ADCSRA |= (1 << ADEN);
  adc_start_convertion();
}

void select_ADC_ch(uint8_t channel)
{
  // Ensure channel is valid (0 to 7 for single-ended input)
  if (channel > 7)
    return; // Invalid channel, exit to avoid errors

  // Update MUX3:0 bits in ADMUX, preserving other bits (e.g., REFS1:0)
  ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);
}


ISR(ADC_vect)
{
  static uint8_t i = 0;
  valorAdc[i] = ADC;
  i++;
  if(i >= ADC_ACTIVE_CHANNELS)
    i = 0;
    
  select_ADC_ch(i);
 
  adc_start_convertion();
}