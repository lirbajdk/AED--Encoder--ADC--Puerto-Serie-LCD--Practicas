#ifndef DISPA_H
#define DISPA_H

#include <Arduino.h>

//--------------------//
#define PRENDIDO 0    //
#define APAGADO 1     //
#define ALTO 1     //
//--------------------//

#define DECIMAL 10
#define DECIMAL_P 11
#define BINARIO_1 2
#define BINARIO_2 3
#define PRESS 2000 //segundos 




#define PARPADEO 500 //tiempo para el parpadeo
#define T_MUX 1 //Tiempo del multiplexado
#define T_MUX_L 500 //Tiempo del multiplexado

uint8_t parpadeo();
void fundis(uint8_t a);
void multiplex(uint16_t a, uint8_t b);

void multiplex_bin(uint16_t a);
void fundis_bin(uint8_t a);

uint8_t dec_bin(uint16_t a);

#endif