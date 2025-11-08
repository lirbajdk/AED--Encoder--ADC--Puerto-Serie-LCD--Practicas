#ifndef ENCODER_H
#define ENCODER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <Arduino.h>

// uint16_t get_AD(uint8_t channel);
// Definición de pines del encoder
#define ENCODER_A PD4   // (PCINT20)
#define ENCODER_B PD5   // (PCINT21)
//#define ENCODER_BTN PD6 // (PCINT22) - opcional
// PARA EL PUERTO C #define ENCODER_B PC2   // (PCINT1)
// PARA EL PUERTO C #define ENCODER_A PC1   // (PCINT0)
// PARA EL PUERTO C //#define ENCODER_BTN PC3 // (PCINT2) - opcional

// Máscaras para los pines del encoder
#define ENCODER_A_MASK (1 << ENCODER_A)
#define ENCODER_B_MASK (1 << ENCODER_B)
//#define ENCODER_BTN_MASK (1 << ENCODER_BTN)
#define DEBNCING 50

#define MAX_MEMORIA 6
#define TIEMPO_FINAL 10000
#define SPEED_DES 50 // velocidad del descuento
#define VALOR_LIM 11 // velocidad del descuento

// Prototipos de funciones
void encoder_init();
void pcint_init();
uint8_t read_encoder_pins();
    uint8_t get_ENCODER();


void encoder(uint8_t modo);
uint8_t encoder_giro(uint8_t enco);
// void set_memoria(uint8_t f, uint8_t c);
void reset_memoria(uint8_t f);
void set_memoria(uint8_t f, uint8_t c);
uint8_t get_memoria(uint8_t f, uint8_t c);

void temporizador();
void sistema_reloj(int8_t a);
void veinte_mas();
void veinte_men();
void descontador_auto();

uint16_t encoder_actualizar(void);


typedef enum
{
    TIME_SET,  // configurar tiempo con encoder
    TIME_RUN,  // temporizador
    TIME_PAUSE // pausado
} timer_state_t;

#ifdef __cplusplus
}
#endif

#endif
