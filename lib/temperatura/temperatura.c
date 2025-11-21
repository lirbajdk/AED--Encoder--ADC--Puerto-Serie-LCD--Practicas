#include "temperatura.h"

// Asume que tienes extern uint16_t get_AD(uint8_t canal); en adc.h

float temperatura_calcular(void) 
{
    uint16_t adc_val = get_AD(1);  // Canal PT100

    // Fórmula original del código: ((adc_val - 100) / 0.00385)
    // Ajusta según tu calibración real
    float temperatura = ((float)(adc_val - 100) / 0.00385);
    
    return temperatura;
}
