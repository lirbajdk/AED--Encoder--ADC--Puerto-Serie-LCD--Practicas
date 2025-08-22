#include <Arduino.h>
#include "ampu.h"
#include "dispa.h"
#include "encoder.h"

// Variables globales
volatile int16_t encoder_count = 0;
volatile uint8_t encoder_state = 0;
volatile uint8_t encoder_prev_state = 0;


// Interrupción por cambio en Puerto B (PCINT0-7)
ISR(PCINT1_vect)
{
    uint8_t current_state = read_encoder_pins();

    // Detectar transición
    if (current_state != encoder_prev_state)
    {
        // Máquina de estados para decodificar el encoder
        uint8_t state_change = (encoder_prev_state << 2) | current_state;

        switch (state_change)
        {
        case 0b0001: // 00 -> 01: giro horario
        case 0b0111: // 01 -> 11: giro horario
        case 0b1110: // 11 -> 10: giro horario
        case 0b1000: // 10 -> 00: giro horario
            encoder_count++;
            break;

        case 0b0010: // 00 -> 10: giro antihorario
        case 0b1011: // 10 -> 11: giro antihorario
        case 0b1101: // 11 -> 01: giro antihorario
        case 0b0100: // 01 -> 00: giro antihorario
            encoder_count--;
            break;
        }
        
        encoder_prev_state = current_state;
    }
}

// Leer estado actual de los pines del encoder
uint8_t read_encoder_pins()
{
    return (PINB & (ENCODER_A_MASK | ENCODER_B_MASK)) >> ENCODER_A;
}

// Inicializar pines del encoder
void encoder_init(void) 
{
    // Configurar pines como entrada con pull-up
    DDRC &= ~(ENCODER_A_MASK | ENCODER_B_MASK | ENCODER_BTN_MASK);
    PORTC |= (ENCODER_A_MASK | ENCODER_B_MASK | ENCODER_BTN_MASK);
    
    // Leer estado inicial
    encoder_prev_state = read_encoder_pins();
}

// Inicializar interrupciones PCINT para Puerto C
void pcint_init(void) 
{
    // Habilitar interrupciones para Puerto C (PCINT1)
    PCICR |= (1 << PCIE1);  // Habilitar PCINT para Puerto C
    
    // Configurar máscara para los pines específicos
    PCMSK1 |= (1 << PCINT8);   // PC0 (ENCODER_A)
    PCMSK1 |= (1 << PCINT9);   // PC1 (ENCODER_B)
    // PCMSK1 |= (1 << PCINT10);  // PC2 (botón - opcional)
    
    // Habilitar interrupciones globales
    sei();
}

void encoder()
{
    int16_t last_count = 0;
    // Leer valor actual de forma segura (deshabilitando interrupciones)
    cli();    
    int16_t current_count = encoder_count;
    sei();
    // Si el contador cambió, mostrar el valor
    if (current_count != last_count)
    {
        last_count = current_count;

        // Parpadear LED para indicar movimiento
        PORTD ^= (1 << PD5);

        // Aquí puedes agregar tu lógica para usar el valor del encoder
        // Por ejemplo: controlar un display, ajustar parámetros, etc.
    }

}