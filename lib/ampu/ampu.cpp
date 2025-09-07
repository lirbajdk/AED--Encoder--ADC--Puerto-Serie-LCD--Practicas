#include "ampu.h"
#include "dispa.h"
#include "timer.h"
#include "adc.h"
#include "encoder.h"

void config_timer0()
{
    TCCR0A = 0b00000010; // modo CTC
    TIMSK0 = 0b00000010; // habilitar interrupción de comparación A
    OCR0A = 249;         //
    TCCR0B = 0b00000011; // prescaler 64
}

void config_IO()
{
    DDRD |= 0b11110000; // Configurar LEDs como salida //este y el de abajo son de los displays
    DDRB |= 0b00001111; // Configurar LEDs como salida //este y el de arriba son de los displays
    // set_bit(DDRB, PB1); // individual para el puntico    // este tmb es del display pero es el pin del puntito

    DDRD |= 0b00001100; // PARA EL ANODO/CATODO (dependiendo de lo tenido)
    DDRB |= 0b00110000; // PARA EL ANODO/CATODO (dependiendo de lo tenido)
}
//////////////////////////////////////////////////////////
//------SECUENCIA-----//
void modo_manual() // uint16_t numero
{
    
    static boto_t boto = BOTO_SET;
    uint16_t n_button  = (uint32_t)get_AD(0) * 500 / 1024;
        // uint16_t enc_pulse_a  = (uint32_t)get_AD(0) * 500 / 1024;
        // uint16_t enc_pulse_b  = (uint32_t)get_AD(0) * 500 / 1024;

        if      (n_button != 0 && ((n_button <= RAN_MIN_1) && (n_button >= RAN_MAX_1))) boto = BOTO_1;
        else if (n_button != 0 && ((n_button <= RAN_MIN_2) && (n_button >= RAN_MAX_2))) boto = BOTO_2;
        else if (n_button != 0 && ((n_button <= RAN_MIN_3) && (n_button >= RAN_MAX_3))) boto = BOTO_3;
        else if (n_button != 0 && ((n_button <= RAN_MIN_4) && (n_button >= RAN_MAX_4))) boto = BOTO_4;

    switch(boto) // sistema para los botones  
    {
    case BOTO_SET: // Etapa de seteo para preguntar cual boto se debe accionar


        break;
  
    case BOTO_1:   // BOTÓN 1
        {
            encoder(CONFIG_9);

        // uint16_t nbin_AD1 = (uint32_t)get_AD(1) * 50 / 200;
        // multiplex(nbin_AD1, BINARIO_1); 
        }
        break;

    case BOTO_2:   // BOTÓN 2
        {
            encoder(CONFIG_99);
        // uint16_t n255_AD1  = (uint32_t)get_AD(1) * 50 / 200;
        // multiplex(n255_AD1, DECIMAL);
        }
        break;

    case BOTO_3:   // BOTÓN 3
        {
            

            static uint32_t time_p = 0;
            if(get_time() >= time_p)
            {
                
            }



            time_p = get_time() + PRESS;
        // uint16_t n1023_AD1  = (uint32_t)get_AD(1) * 5000 / 4995;
        // multiplex(n1023_AD1, DECIMAL);
        }
        break;
        
    case BOTO_4:    // BOTÓN 4
        {
            encoder(CONFIG_CUENTA);
        uint16_t n4995_AD1  = (uint32_t)get_AD(1) * 5000 / 1024;
        multiplex(n4995_AD1, DECIMAL);
        }
        break;
    }
}

//------SECUENCIA-----//
modo_t modo = MANUAL;
//--------MODO--------//

void mood()
{
    modo_manual();

    select_ADC_ch(0);
}
