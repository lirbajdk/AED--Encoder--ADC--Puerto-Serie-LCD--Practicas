#include <Arduino.h>
#include "ampu.h"
#include "adc.h"
#include "encoder.h"

//-------------AED (Encoder, ADC, Puerto Serie,LCD) Practicas en clase-------------//
//git config --global user.name pablo
//git config --global user.email pablo@mail.com

int main()
{
  /* Inicialización para manejo de ADC*/
    initADC0();
    ADCSRA |= (1 << ADSC);

  /* Inicialización para manejo de ENCODERs*/
    encoder_init();
    pcint_init();

  /* Configuración de Puertos*/
    config_IO();
    config_timer0();
  sei();
  
  while (1)
  {
    asm("NOP"); // ILUVIT
    // mood(); // ADC
    encoder();

  }
}
