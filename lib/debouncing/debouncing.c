#include "debouncing.h"

uint8_t estado_botn()
{
    static estado_bot_t bot_state = SUELTO_BOT;
    // copia del tiempo, que uso para comparar el debouncing
    static uint32_t time_debounce_1 = 0;

    static int8_t estado_final = 1;
    switch (bot_state)
    {
    case SUELTO_BOT:       //--estado del botón sin apretar--
    {
        if (BOT_ENCO == 0) // APRETADO
        {
            bot_state = SUELTO_APRETADO_BOT;
            time_debounce_1 = get_time();
        }
        //------------------------//
    }
        break;
    //---------------------------------------------------------------//
    case SUELTO_APRETADO_BOT: //--estado del botón que pasa de suelto a apretado--
    {    
        if (get_time() >= time_debounce_1 + DEBOUNCING)
        {
            bot_state = APRETADO_BOT; // se confirmó el pulso, no rebote
            estado_final = APRETADO;
        }
    }
        break;
    //---------------------------------------------------------------//
    case APRETADO_BOT:     //--estado del botón apretado efectivamente--
    {   
        if (BOT_ENCO == 1) // SUELTO // si pongo 0 acá empeiza a subir chetooo malll
        {
            bot_state = APRETADO_SUELTO_BOT;
            time_debounce_1 = get_time();
        }
        if (get_time() >= time_debounce_1 + TRES_SEGUNDOS)
        {
            bot_state = TRES_BOT;
        }
        //------------------------//
    }
        break;
    //---------------------------------------------------------------//
    case APRETADO_SUELTO_BOT: //--estado del botón que pasa de apretado a suelto--
    {    
        if (get_time() >= time_debounce_1 + DEBOUNCING)
        {
            bot_state = SUELTO_BOT;
            estado_final = SUELTO;
        }
    }
        break;
    //---------------------------------------------------------------//
    case TRES_BOT:                  //--estado del botón que pasa de apretado a suelto--
    {
        estado_final = TRES_ESTADO; // <--- ESTA ES LA LÍNEA QUE FALTABA
        if (BOT_ENCO != 0)          // apretado
            bot_state = APRETADO_SUELTO_BOT;
        else
            bot_state = TRES_BOT;
    }
        break;
    }
    return estado_final;
}