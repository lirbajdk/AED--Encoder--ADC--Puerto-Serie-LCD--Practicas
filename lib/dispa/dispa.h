#ifndef DISPA_H
#define DISPA_H

#ifdef __cplusplus
extern "C" {
#endif

#include <Arduino.h>

//--------------------//
#define PRENDIDO 0    //
#define APAGADO 1     //
#define ALTO 1     //
//--------------------//

//--------------------//
#define DECIMAL 10
#define DECIMAL_P 11
#define BINARIO_1 2
//--------------------//
#define SEC_0 0
#define SEC_1 1
#define SEC_2 2
#define SEC_3 3
#define SEC_4 4
#define SEC_5 5
#define SEC_6 6
//--------------------//

// #define BINARIO_2 3
#define PRESS 2000 //segundos 
// osciloscopio 




#define PARPADEO 500 //tiempo para el parpadeo
#define T_MUX 2 //Tiempo del multiplexado
#define T_MUX_LAR 500 //Tiempo del multiplexado

uint8_t parpadeo();
void fundis(uint8_t a);
void multiplex(uint16_t a, uint8_t b);

void fundis_secuen(uint8_t a);
void multiplex_secuen(uint32_t a, uint8_t b, uint16_t c);

void multiplex_bin(uint16_t a);
void fundis_bin(uint8_t a);
void estela(uint8_t a);

uint8_t dec_bin(uint16_t a);


#ifdef __cplusplus
}
#endif


#endif