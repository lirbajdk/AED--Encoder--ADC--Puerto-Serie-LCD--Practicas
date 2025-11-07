#include <Arduino.h>
#include "ampu.h"
#include "dispa.h"
#include "timer.h"
#include "encoder.h"
#include "debouncing.h"
#include "driver_lcd.h"
#include "manjo_lcd.h"
    #include <util/delay.h>
    #include "stdio.h"
    #include "stdlib.h"


uint8_t encoder_count = 2;
////////////////////////////////////////////////////////
// Interrupción por cambio en Puerto C (PCINT8-14)
// PARA LOS PUERTOS C ISR(PCINT1_vect)
ISR(PCINT2_vect)
{
    // static uint32_t last_button_time = 0;

    // uint8_t e_flg_bot = 0;
    uint8_t current_state = read_encoder_pins();
    static uint8_t encoder_prev_state = 0;

    uint8_t state_change = (encoder_prev_state << 2) | current_state;
    uint8_t boton_presionado = estado_botn(); /////////REVISAR

    // Detectar transición
    if (current_state != encoder_prev_state && boton_presionado == 1)
    {
        // Máquina de estados para decodificar el encoder
        switch (state_change)
        {
        case 0b0001: // 00 -> 01: giro horario
        case 0b0111: // 01 -> 11: giro horario
        case 0b1110: // 11 -> 10: giro horario
        case 0b1000: // 10 -> 00: giro horario
            encoder_count = 1;
            // enco_cnt_seg == 1 ? enco_cnt_seg++ : enco_cnt_seg = 1;
            break;

        case 0b0010: // 00 -> 10: giro antihorario
        case 0b1011: // 10 -> 11: giro antihorario
        case 0b1101: // 11 -> 01: giro antihorario
        case 0b0100: // 01 -> 00: giro antihorario
            encoder_count = 0;
            // enco_cnt_seg == 0 ? enco_cnt_seg-- : enco_cnt_seg = 0;
            break;
        }
        encoder_prev_state = current_state;
    }
}
////////////////////////////////////////////////////////
    uint8_t get_ENCODER()
    {
        return encoder_count;
    }
////////////////////////////////////////////////////////
// Leer estado actual de los pines del encoder---INICIO-
uint8_t read_encoder_pins()
{
    return (PIND & (ENCODER_A_MASK | ENCODER_B_MASK)) >> ENCODER_A;

    // PARA EL PUERTO C return (PINC & (ENCODER_A_MASK | ENCODER_B_MASK)) >> ENCODER_A;
}
// Leer estado actual de los pines del encoder----FIN---
////////////////////////////////////////////////////////
// Inicializar pines del encoder
void encoder_init(void)
{
    // Configurar pines como entrada con pull-up
    DDRD &= ~(ENCODER_A_MASK | ENCODER_B_MASK);
    PORTD |= (ENCODER_A_MASK | ENCODER_B_MASK);

    // PARA EL PUERTO C DDRC &= ~(ENCODER_A_MASK | ENCODER_B_MASK); // | ENCODER_BTN_MASK);
    // PARA EL PUERTO C PORTC |= (ENCODER_A_MASK | ENCODER_B_MASK); // | ENCODER_BTN_MASK);
}
// Inicializar interrupciones PCINT para Puerto C
void pcint_init(void)
{
    // Habilitar interrupciones para Puerto D (PCINT16–23)
    PCICR |= (1 << PCIE2);

    // Configurar máscara para los pines específicos
    PCMSK2 |= (1 << PCINT20); // PD4 (ENCODER_A)
    PCMSK2 |= (1 << PCINT21); // PD5 (ENCODER_B)
    // PCMSK2 |= (1 << PCINT22); // PD6 (botón - opcional)

    // PARA LOS PUERTOS C // Habilitar interrupciones para Puerto C (PCINT1)
    // PARA LOS PUERTOS C PCICR |= (1 << PCIE1); // Habilitar PCINT para Puerto C
    // PARA LOS PUERTOS C 
    // PARA LOS PUERTOS C // Configurar máscara para los pines específicos
    // PARA LOS PUERTOS C PCMSK1 |= (1 << PCINT9);  // PC0 (ENCODER_A)
    // PARA LOS PUERTOS C PCMSK1 |= (1 << PCINT10); // PC1 (ENCODER_B)
    // PARA LOS PUERTOS C // PCMSK1 |= (1 << PCINT11); // PC2 (botón - opcional)
    
    // Habilitar interrupciones globales
    sei();
}
////////////////////////////////////////////////////////
static uint16_t numero_g = 0;
////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
// Mostrar número en LCD
void mostrar_numero_LCD(void)
{
    char str[17];
    memset(str, 0, sizeof(str));
    sprintf(str, "VALOR: %4u    ", numero_g);
    LCD_SetCursor(1, 0);
    _delay_ms(2);
    LCD_Msg2LCD(str);
}
////////////////////////////////////////////////////////
// Función principal de manejo del encoder
void encoder_actualizar(void)
{
    cli();
    uint8_t current_count = encoder_count;
    sei();

    switch (current_count)
    {
    case 0: // Giro antihorario
        if (numero_g > 0)
            numero_g--;
        encoder_count = 2;
        mostrar_numero_LCD();
        break;

    case 1: // Giro horario
        if (numero_g < 9999)
            numero_g++;
        encoder_count = 2;
        mostrar_numero_LCD();
        break;

    case 2: // Sin cambio
    default:
        break;
    }
}
////////////////////////////////////////////////////////
////////////////////////////////////////////////////////
// SISTEMA COMÚN BOTONES----------FIN-------------------
////////////////////////////////////////////////////////
/*-----------------------------------------*/
static uint8_t vec_mem[2][MAX_MEMORIA] = {
    {0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0}};
/*-----------------------------------------*/
// indices de columna para cada fila
static uint8_t ind_col[2] = {0, 0};
/*-----------------------------------------*/
void set_memoria(uint8_t fila, uint8_t dto)
{
    if (ind_col[fila] < MAX_MEMORIA)
    {
        vec_mem[fila][ind_col[fila]] = dto;
        ind_col[fila]++; // avanzo a la siguiente columna
    }
    else
    {
        // reinciar al llegar al maximo, si lo vacio puedo dejar que deje de aumentar el coso así se guardan los valores a largas distancias
        ind_col[fila] = 0;
        vec_mem[fila][ind_col[fila]] = dto;
    }
}
/*-----------------------------------------*/
// geter para la posición unica de la matriz
uint8_t get_memoria(uint8_t fila, uint8_t colum)
{
    return vec_mem[fila][colum];
}
/*-----------------------------------------*/
// Reinicio de fila
void reset_memoria(uint8_t fila)
{
    ind_col[fila] = 0;
    for (uint8_t i = 0; i < MAX_MEMORIA; i++)
        vec_mem[fila][i] = 0;
}
/*-----------------------------------------*/



/*
////////////////////////////////////////////////////////
// Es para pasar de 1:00 a 0:59 y no 0:99
void veinte_men()
{
    if ((numero_g / 10) % 10 >= 6)
    {
        numero_g -= 100;
        numero_g += 60;
    }
}
// Es para pasar de 0:59 a 1:00 y no 0:60
void veinte_mas()
{
    if ((numero_g / 10) % 10 >= 6)
    {
        numero_g += 100;
        numero_g -= 60;
    }
}
////////////////////////////////////////////////////////
// valor del tempo según el giro del encoder---INICIO---
void sistema_reloj(int8_t snt_g) // snt_g = sentido de giro
{
    if (snt_g > 0) // giro horario
    {
        if (numero_g < 5959) // limite max
        {
            numero_g++;
            veinte_mas(); // (0:59 -> 1:00 no 0:60)
        }
    }
    else if (snt_g < 0) // giro antihorario
    {
        if (numero_g > 0) // limite min
        {
            numero_g--;
            veinte_men(); // (1:00 -> 0:59 no 0:99)
        }
    }
}
// valor del tempo según el giro del encoder----FIN-----
////////////////////////////////////////////////////////
// CUENTA REGRESIVA--------------INICIO-----------------
void descontador_auto()
{ //*tiempo copia del tiempo que crea el desconteo* /
    static uint32_t time_stamp = 0;

    if (get_time() > time_stamp)
    {
        time_stamp = get_time() + SPEED_DES;
        numero_g--;
    }
}
// CUENTA REGRESIVA---------------FIN-------------------
////////////////////////////////////////////////////////

*/