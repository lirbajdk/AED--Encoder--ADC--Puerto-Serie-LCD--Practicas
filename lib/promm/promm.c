#include <Arduino.h>
#include "ampu.h"
#include "promm.h"


uint16_t media_movil(uint16_t adc_medida) {
    static uint16_t copia_medida;
    static float filtrado = 0;

    filtrado = filtrado + ALPHA * ((float)adc_medida - filtrado);

    if (adc_medida < copia_medida + 100 && adc_medida > copia_medida - 100)
    {
        return copia_medida;
    }else{
        return (uint16_t)filtrado;
        copia_medida = adc_medida;
    }
}