#include <Arduino.h>
#include "ampu.h"
#include "dispa.h"
#include "timer.h"
#include "encoder.h"

// Variables globales
uint8_t encoder_count = 2;
//uint8_t enco_cnt_seg = 2;

// Interrupción por cambio en Puerto C (PCINT8-14)
ISR(PCINT1_vect)
{
    uint8_t current_state = read_encoder_pins();
    
    static uint8_t encoder_prev_state = 0;

    uint8_t state_change = (encoder_prev_state << 2) | current_state;
    // Detectar transición
    if (current_state != encoder_prev_state)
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
}

// Leer estado actual de los pines del encoder
uint8_t read_encoder_pins()
{
    return (PINC & (ENCODER_A_MASK | ENCODER_B_MASK)) >> ENCODER_A;
}

// Inicializar pines del encoder
void encoder_init(void) 
{
    // Configurar pines como entrada con pull-up
    DDRC &= ~(ENCODER_A_MASK | ENCODER_B_MASK);
    PORTC |= (ENCODER_A_MASK | ENCODER_B_MASK);
    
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
    // PCMSK1 |= (1 << PCINT10);  // PC2 (botón - opcional)
    
    // Habilitar interrupciones globales
    sei();
}

void encoder()
{
    //static uint32_t time = 0; //uint16_t last_count = 0;    //uint8_t cnt = read_encoder_pins();    //uint8_t last_state = 0;
    static uint8_t cnt = 0;  
    uint8_t remapeo = (cnt * 15) / 255;  
 
    // Leer valor actual de forma segura (deshabilitando interrupciones)
    cli();    
    uint8_t current_count = encoder_count;
    sei();

    switch (current_count)
    {
    case 0: 
        //multiplex(cnt, DECIMAL); // cambios entre BINARIO_1 o el _2 y DECIMAL para variar entre puntos
        cnt++;
        encoder_count = 2;
        /*cnt > 99 ? cnt = 99 : cnt; // con estas condiciones ternarias puedo hacer que cambia para qeu vaya literalmetne solo de 0 a 9 y de 9 a 0, o que vaya de 0 a 9 y vuelva a 0 o al reves
        cnt <= 0 ? cnt = 0 : cnt;*/

        break;
    case 1:
        //multiplex(cnt, DECIMAL);
        cnt--;
        encoder_count = 2;
        /*cnt <= 1 ? cnt = 1 : cnt;
        cnt > 99 ? cnt = 99 : cnt;*/

        break;
    case 2:
        multiplex(remapeo, BINARIO_1);
        break;    
    }
}