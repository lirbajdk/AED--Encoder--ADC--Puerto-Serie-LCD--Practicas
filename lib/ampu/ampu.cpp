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

//static uint8_t fin = 0;

//------SECUENCIA-----//
void modo_manual() // uint16_t numero
{
    static boto_t boto = BOTO_SET;
    uint16_t n_button  = (uint32_t)get_AD(0) * 500 / 1024;
    static uint16_t est_ant_bot = 0;
    //            static uint16_t est_ant_bot1 = 0;

    //static uint32_t time = 0;
    //static bool permiso = true;
        // uint16_t enc_pulse_a  = (uint32_t)get_AD(0) * 500 / 1024;
        // uint16_t enc_pulse_b  = (uint32_t)get_AD(0) * 500 / 1024;

        
    switch(boto) // sistema para los botones  
    {
    case BOTO_SET: // Etapa de seteo para preguntar cual boto se debe accionar
    { 
        multiplex(1111, DECIMAL);
        if (n_button != 0 && est_ant_bot <= 10)
        {
            if      (n_button != 0 && BOTON_1) boto = BOTO_1;
            else if (n_button != 0 && BOTON_2) boto = BOTO_2;
            //else if (n_button != 0 && BOTON_3) multiplex(n_button, DECIMAL); //boto = BOTO_3;
            else if (n_button != 0 && BOTON_4) boto = BOTO_4;
        }
        est_ant_bot = n_button;
    }
        break;
  
    case BOTO_1:   // BOTÓN 1
    {
    /*-----------------------------------------------*/
        //if (n_button != 0 && BOTON_3) 
            fun_mem(CONFIG_9, n_button);
        
            //encoder(CONFIG_9);
    /*-----------------------------------------------*/
    /*SI SE DESEA VOLVER O ESTRAR EN OTRA CONFIGURACIÓN    !permiso*/
    if ((n_button != 0 && BOTON_2)) boto = BOTO_SET;
        est_ant_bot = n_button;
    } 
        break;

    case BOTO_2:   // BOTÓN 2
    {  
    /*-----------------------------------------------*/
        //if (n_button != 0 && BOTON_3) 
            fun_mem(CONFIG_99, n_button);
        //else if (fin == 0)
          //  encoder(CONFIG_99);
    /*-----------------------------------------------*/
    /*SI SE DESEA VOLVER O ESTRAR EN OTRA CONFIGURACIÓN*/
    if (n_button != 0 && BOTON_1) boto = BOTO_SET;
        est_ant_bot = n_button;
    }   
        break;

    case BOTO_3:   // BOTÓN 3
    { 
            // XD me quédó libre
    }
        break;
        
    case BOTO_4:    // BOTÓN 4
    {    
        encoder(CONFIG_CUENTA);


    /*SI SE DESEA VOLVER O ESTRAR EN OTRA CONFIGURACIÓN*/
    if (n_button != 0 && ((n_button <= RAN_MIN_4) && (n_button >= RAN_MAX_4))) boto = BOTO_SET;
    }
        break;
    }
}

void fun_mem(uint8_t cngrcn, uint16_t n_button) //configuración, valor del adc    // multiplex(n_button, DECIMAL);
{
    // static uint32_t time_p = 0; // para detectar pulsación lsrga
    // static uint8_t psron_3 = 0;     // parte de la detección es mejor dicho el activador 
    static uint8_t fin = 1; // flag para seguir usando el encoder sino sigo cambiando valores
    static uint16_t est_ant_bot3 = 0;
    // si presiono botón 3, avanzo por columnas
    static uint8_t col = 0;
    uint8_t num_guar = get_memoria(cngrcn, col);  

    if (fin == 0) multiplex(num_guar, DECIMAL);
      
    if ((n_button != 0 && BOTON_3) && est_ant_bot3 <= 10) // && est_ant_bot3 <= 10) 
    {
        fin = 0;            
        // multiplex(num_guar, DECIMAL);  // mostrar valor en display
        col++;  
        if (col >= MAX_MEMORIA) 
        {
            col = 0; 
            fin = 1;
        }
        multiplex(num_guar, DECIMAL);  
        //if (get_time() >= time_p)
        //{
        //    psron_3 = 1;
        //    time_p = get_time() + SEGUN_3;
        //}else psron_3 = 0;
        
        
    }else if (!(n_button != 0 && BOTON_3) && fin == 1)
     encoder(cngrcn);
    //else if((n_button != 0 && BOTON_3) && (psron_3))
    //{
    //    reset_memoria(cngrcn);
    //    time_p = get_time() + SEGUN_3;
    //    multiplex(2222, DECIMAL);
    //}

    est_ant_bot3 = n_button;
}



//------SECUENCIA-----//
modo_t modo = MANUAL;
//--------MODO--------//

void mood()
{
    modo_manual();

    select_ADC_ch(0);
}
