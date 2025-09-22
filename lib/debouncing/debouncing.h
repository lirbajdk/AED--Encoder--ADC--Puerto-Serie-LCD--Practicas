#ifndef DEBOUNCING_H
#define DEBOUNCING_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <Arduino.h>
#include "timer.h"

//-----DEBOUNCING-----//
#define DEBOUNCING 40 // tiempo de rebote del pulsador
#define APRETADO 0
#define SUELTO 1

#define TRES_ESTADO 3
//-----DEBOUNCING-----//

/////////////////////////////////////////
////EL TIEMPO PARA YA SABËS Q
////////////////////////////////////////
#define TRES_SEGUNDOS 3000 // para el modo rapido/automatico
#define ONE_SEGUNDO 1000   // la velocidad del modo rapido/automaticp
//-----DEBOUNCING-----//
////////////////////////
//--------------BOTS--------------//
#define BOT_ENCO ((PINC >> PC3) & 0x01)
#define BOT2 ((PINC >> PC5) & 0x01)
#define BOT3 ((PINC >> PC4) & 0x01)
    // #define BOT4 ((PINC >> PC2) & 0x01)
    //--------------BOTS--------------//

    // extern volatile uint16_t time;

    int8_t estado_botn();
    int8_t estado_botn2();
    int8_t estado_botn3();

    //-----DEBOUNCING-----//   MEFFFFF :D BOTÖN 1
    typedef enum
    {
        SUELTO_BOT,
        SUELTO_APRETADO_BOT,
        APRETADO_BOT,
        APRETADO_SUELTO_BOT,
        TRES_BOT

    } estado_bot_t;
    //-----DEBOUNCING-----//   MEFFFFF :D BOTÖN 2

#ifdef __cplusplus
}
#endif

#endif