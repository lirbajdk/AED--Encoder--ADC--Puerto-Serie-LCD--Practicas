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
    static uint16_t est_ant_bot = 0;
                static uint16_t est_ant_bot1 = 0;

    static uint32_t time = 0;
    //static bool permiso = true;
        // uint16_t enc_pulse_a  = (uint32_t)get_AD(0) * 500 / 1024;
        // uint16_t enc_pulse_b  = (uint32_t)get_AD(0) * 500 / 1024;

        
    switch(boto) // sistema para los botones  
    {
    case BOTO_SET: // Etapa de seteo para preguntar cual boto se debe accionar
        
            if (n_button != 0 && est_ant_bot1 == 0)
            {
                if      (n_button != 0 && BOTON_1) boto = BOTO_1;
                else if (n_button != 0 && BOTON_2) boto = BOTO_2;
                else if (n_button != 0 && BOTON_3) boto = BOTO_3;
                else if (n_button != 0 && BOTON_4) boto = BOTO_4;
                multiplex(1111,DECIMAL);
            }
            est_ant_bot = n_button;
        
        break;
  
    case BOTO_1:   // BOTÓN 1
        
        /*-----------------------------------------------*/
            encoder(CONFIG_9);
            if (n_button != 0 && BOTON_3) 
                fun_mem(CONFIG_9, n_button) ;
        /*-----------------------------------------------*/
        /*SI SE DESEA VOLVER O ESTRAR EN OTRA CONFIGURACIÓN    !permiso*/
        if ((n_button != 0 && BOTON_2)) boto = BOTO_SET;
            est_ant_bot = n_button;
           
        break;

    case BOTO_2:   // BOTÓN 2
        
        /*-----------------------------------------------*/
            encoder(CONFIG_99);
            if (n_button != 0 && BOTON_3) 
                fun_mem(CONFIG_99, n_button) ;
        /*-----------------------------------------------*/
        /*SI SE DESEA VOLVER O ESTRAR EN OTRA CONFIGURACIÓN*/
        if (n_button != 0 && BOTON_1) boto = BOTO_SET;
            est_ant_bot = n_button;
        
        break;

    case BOTO_3:   // BOTÓN 3
        
            // XD me quédó libre
        
        break;
        
    case BOTO_4:    // BOTÓN 4
        
            encoder(CONFIG_CUENTA);


        /*SI SE DESEA VOLVER O ESTRAR EN OTRA CONFIGURACIÓN*/
        if (n_button != 0 && ((n_button <= RAN_MIN_4) && (n_button >= RAN_MAX_4))) boto = BOTO_SET;
        
        break;
    }
}

void fun_mem(uint8_t cngrcn, uint16_t n_button)
{
    static uint32_t time_p = 0;
    /*if(get_time() >= time_p)
            {
                
                time_p = get_time() + PRESS;
            }*/
    static uint8_t press = 0;   // estado del botón
    static uint32_t press_start = 0;  // cuándo empezó la pulsación
        

    /*SI SE DESEA VOLVER O ESTRAR EN OTRA CONFIGURACIÓN*/
    //if (n_button != 0 && BOTON_3) boto = BOTO_SET;

    if (n_button != 0 && get_time() >= time_p)
    {
        /* code */
    }
    


    if ((n_button != 0 && BOTON_3) && !press) 
    {   press = 1;  press_start = get_time();    }// guardamos el tiempo de inicio
    
    else if (n_button == 0 && press) 
    {
        // Se acaba de soltar -> medir duración
        uint32_t duracion = get_time() - press_start;

        if (duracion >= SEGUN_3){ // >>> PULSACIÓN LARGA
            
            multiplex(255,BINARIO_1);
        }else{ // >>> PULSACIÓN CORTA
           /*for (static uint8_t i = 0; i < MAX_MEMORIA; i++)
                {   ;     }*/
            multiplex(15,BINARIO_1);

                // boto = BOTO_SET;  
            }
            press = 0; // reset
        }

        /* if (val == 0 && n_button != 0)
        {
            if (get_time() >= time_3)
            {
                
                time_3 = get_time() + SEGUN_3;            
            }
            
        }else{

        }
        */
        

    }

//------SECUENCIA-----//
modo_t modo = MANUAL;
//--------MODO--------//

void mood()
{
    modo_manual();

    select_ADC_ch(0);
}
