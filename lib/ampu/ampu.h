#ifndef AMPU_H
#define AMPU_H

#include <Arduino.h>

//-----DEBOUNCING-----//
#define APRETADO 0
#define SUELTO 1
//--------------------//
#define set_bit(SFR, bit) SFR |= (1 << bit)
#define clear_bit(SFR, bit) SFR &= ~(1 << bit)
//--------------------//
#define CERO 0

//-----RANGO DE LAS DE TENSIONES-----//
/*---TENSIÓN _1 / BOTÓN _1---*/
#define RAN_MIN_1 115 + 8
#define RAN_MAX_1 115 - 8
/*---TENSIÓN _2 / BOTÓN _2---*/
#define RAN_MIN_2 237 + 8
#define RAN_MAX_2 237 - 8
/*---TENSIÓN _3 / BOTÓN _3---*/
#define RAN_MIN_3 152 + 8
#define RAN_MAX_3 152 - 8
/*---TENSIÓN _4 / BOTÓN _4---*/
#define RAN_MIN_4 83 + 8
#define RAN_MAX_4 83 - 8

// #define DECIMAL 10
// #define BINARIO 2

void config_timer0();
void config_IO();

void modo_manual(void);     // uint16_t numero //MODO NURMALINUSS DE SESTOOO

void mood(void);

////////////////////////
//--------MODO--------//
typedef enum
{
    MANUAL,
    AUTOMATICO
} modo_t;
//--------MODO--------//
////////////////////////
//--------------------//
typedef enum
{
    BOTO_1,
    BOTO_2,
    BOTO_3,
    BOTO_4,
    BOTO_SET
}boto_t;
//--------------------//
////////////////////////
//----CONFIGURACÓN----//
typedef enum
{
    CONFIG_9,
    CONFIG_99,
    CONFIG_CUENTA
}config_t;
//----CONFIGURACÓN----//
////////////////////////
//--------------------//



#endif