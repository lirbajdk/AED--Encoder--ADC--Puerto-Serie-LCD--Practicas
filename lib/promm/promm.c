#include <Arduino.h>
#include "ampu.h"
#include "promm.h"


uint16_t bufferADC[N_];
uint8_t indice = 0;
uint32_t suma = 0;

uint16_t media_movil(uint16_t nuevo_valor) {
    // Restar el valor viejo y sumar el nuevo
    suma -= bufferADC[indice];
    bufferADC[indice] = nuevo_valor;
    suma += nuevo_valor;

    // Avanzar el índice circular
    indice++;
    if (indice >= N_) indice = 0;

    // Devolver el promedio
    return (suma / N_);
}


