#include <Arduino.h>
#include "ampu.h"
#include "dispa.h"
#include "timer.h"
#include "encoder.h"

// Variables globales
uint8_t encoder_count = 2;
uint8_t enco_bot = 0;
//uint8_t enco_cnt_seg = 2;

// Interrupción por cambio en Puerto C (PCINT8-14)
ISR(PCINT1_vect)
{
    static uint32_t last_button_time = 0;

    //uint8_t e_flg_bot = 0;   
    uint8_t current_state = read_encoder_pins();
    
    static uint8_t encoder_prev_state = 0;

    uint8_t state_change = (encoder_prev_state << 2) | current_state;
    
    uint8_t boton_presionado = (read_button() == 0);
    
    // Detectar transición
    if (current_state != encoder_prev_state && !boton_presionado)
    {
        // Máquina de estados para decodificar el encoder
        switch (state_change)
        {
        case 0b0001: // 00 -> 01: giro horario
        case 0b0111: // 01 -> 11: giro horario
        case 0b1110: // 11 -> 10: giro horario
        case 0b1000: // 10 -> 00: giro horario
            encoder_count = 1;
            //enco_cnt_seg == 1 ? enco_cnt_seg++ : enco_cnt_seg = 1;
            break;

        case 0b0010: // 00 -> 10: giro antihorario
        case 0b1011: // 10 -> 11: giro antihorario
        case 0b1101: // 11 -> 01: giro antihorario
        case 0b0100: // 01 -> 00: giro antihorario
            encoder_count = 0;
           //enco_cnt_seg == 0 ? enco_cnt_seg-- : enco_cnt_seg = 0;
            break;
        }
        encoder_prev_state = current_state;
    }
        if (read_button() == 0) // Botón presionado
    {
        static uint32_t time = get_time();
        if ((time - last_button_time) > DEBNCING) 
        {
            enco_bot = !enco_bot;  // Toggle del estado del botón
            last_button_time = time;
        }
    }



    /*
    if (read_button() == 0) 
    { // Botón presionado (lógica invertida por pull-up)
        if (get_time() >= tiempo) 
        {
            enco_bot = ~enco_bot;
            tiempo = get_time() + DEBOUNCING;
        }
    }*/
}

// Leer estado actual de los pines del encoder
uint8_t read_encoder_pins()
{
    return (PINC & (ENCODER_A_MASK | ENCODER_B_MASK)) >> ENCODER_A;
}

// Leer estado del botón
uint8_t read_button() {
    return (PINC & ENCODER_BTN_MASK); // 0 = presionado, 1 = no presionado
}

// Inicializar pines del encoder
void encoder_init(void) 
{
    // Configurar pines como entrada con pull-up
    DDRC &= ~(ENCODER_A_MASK | ENCODER_B_MASK | ENCODER_BTN_MASK);
    PORTC |= (ENCODER_A_MASK | ENCODER_B_MASK | ENCODER_BTN_MASK);
    
    // Leer estado inicial
    //encoder_prev_state = read_encoder_pins();
}

// Inicializar interrupciones PCINT para Puerto C
void pcint_init(void) 
{
    // Habilitar interrupciones para Puerto C (PCINT1)
    PCICR |= (1 << PCIE1);  // Habilitar PCINT para Puerto C
    
    // Configurar máscara para los pines específicos
    PCMSK1 |= (1 << PCINT9);   // PC0 (ENCODER_A)
    PCMSK1 |= (1 << PCINT10);   // PC1 (ENCODER_B)
    PCMSK1 |= (1 << PCINT11);  // PC2 (botón - opcional)
    
    // Habilitar interrupciones globales
    sei();
}

void encoder(uint8_t m)
{
    // para indicar el valor del remapeo puede ser 9 o 99
    uint8_t slc = 0;
    uint8_t vec_fil = 0;
    switch (m)
    {
/************************ */
    case CONFIG_9:
        slc = 9;
        vec_fil = 0; 
        break;
/************************ */
    case CONFIG_99:
        slc = 99;
        vec_fil = 1;
        break;
/************************ */
    case CONFIG_CUENTA:

        break;
    }
    /*--------------------------------------*/
    static uint8_t vec_mem[2][6] = {
                    {0,0,0,0,0,0},
                    {0,0,0,0,0,0}  };
    static uint8_t cnt = 0;  
    uint8_t remapeo = (cnt * slc) / 255;  // si remapeo = (cnt * 15) / 255, es para mostrar en binario, si es de 0 
    static uint8_t ea_enco_bot = 0; // estado anteioro del eje del encoder
    
    // Leer valor actual de forma segura (deshabilitando interrupciones)
    cli();    
    uint8_t current_count = encoder_count;
    sei();
    /*-----------------------------------------*/
    /*------------GUARDA DE MEMORIA------------*/
    if(enco_bot != 0 && ea_enco_bot != 1) 
    {
        uint8_t clic_enco = remapeo;
        for (static uint8_t i = 0; i < MAX_MEMORIA; i++)
        {   vec_mem[vec_fil][i] = clic_enco;     }

    }ea_enco_bot = enco_bot;
    /*------------GUARDA DE MEMORIA------------*/
    /*-----------------------------------------*/
    /*-----------_SISTEMA-DE-ELECCIÓN_para-9-y-99_-----------*/
    switch (current_count)
    {
    /***********************************/
    case 0: // AUMENTO DE VALORES
        cnt++;
        remapeo == slc ? remapeo = slc : remapeo; // con estas condiciones ternarias puedo hacer que cambia para qeu vaya literalmetne solo de 0 a 9 y de 9 a 0, o que vaya de 0 a 9 y vuelva a 0 o al reves
        encoder_count = 2;

        break;
    /***********************************/
    case 1: // DESAUMENTO DE VALORES
        cnt--;
        remapeo == 1 ? remapeo = 1 : remapeo;  //limites para que no se zarpe del 0 a 99 o del 99 al 0, es goti 
        encoder_count = 2;

        break;
    /***********************************/
    case 2: // PARA MOSTRAR EN DISPLAYS
        multiplex(remapeo, DECIMAL);
        break; 
    /***********************************/   
    }
    /*-----------_SISTEMA-DE-ELECCIÓN_para-9-y-99_-----------*/

}