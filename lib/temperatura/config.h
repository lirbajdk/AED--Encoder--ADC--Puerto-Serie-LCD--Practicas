#ifndef CONFIG_H
#define CONFIG_H

#include <avr/io.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <util/delay.h>

// Pines actuadores
#define CALOVENTOR  PD2
#define VENTILADOR  PD3
#define ALARMA      PC6

// Constantes físicas
#define VCC         5000UL    // mV
#define R_FIJA      100
#define V_REF       5.0
#define ADC_RES     1023.0

// Tiempo de refresco menú
#define MUXomg      200

// Estados botón encoder
#define APRETADO    1
#define SUELTO      0

// Botones externos por divisor
#define BOTON_1     (n_button > 400 && n_button < 600)
#define BOTON_2     (n_button > 200 && n_button < 400)
#define BOTON_4     (n_button < 100)

// Índices de memoria
#define MEMORIA_TEMP  0
#define MEMORIA_HYST  1
#define MEMORIA_ALAR  2

#define ENTERO      0
#define DECIMAL_T   1
#define INFERIOR    2
#define SUPERIOR    3

// Modos del menú
typedef enum {
    ESPERA_ORDEN,
    SETEO_T_DESEADA,
    SETEO_HISTERESYS,
    SETEO_ALARMAS,
    SERIE_RS232
} modos_set_t;

typedef enum {
    F_SIN_ELECCION,
    F_MIDIENDO,
    F_CONFIGURANDO
} flag_modo_t;

// Estados para encoder
#define CNT_TEMP_1   1
#define CNT_TEMP_2   2
#define CNT_HYST_1   3
#define CNT_HYST_2   4
#define CNT_ALAR_1   5
#define CNT_ALAR_2   6
#define CNT_BACK_1   7
#define CNT_BACK_2   8

// Estados para visualización
#define VER1 9
#define VER2 10
#define VER3 11
#define VER4 12
#define VER5 13
#define VER6 14
#define VER7 15
#define VER8 16

// Estados para alarmas y hyst
#define ALAR_SIN_DEF 0
#define ALAR_INF 1
#define ALAR_SUP 2
#define HYST_SIN_DEF 0
#define HYST_INF 1
#define HYST_SUP 2

#define A_SIN_SELEC 0
#define A_I_SELEC 1
#define A_S_SELEC 2
#define H_SIN_SELEC 0
#define H_I_SELEC 1
#define H_S_SELEC 2

#define SIGNO_INF -1
#define SIGNO_SUP 1
#define CERO 0

#define SET 1
#define RESET 0
#define SETEADO 1

// Modos encoder
#define CARGA 0
#define MODO_MEDICION 1
#define MODO_CONFIGURAR 2

// Estados sensor
typedef enum {
    LOWER_LEVEL_ACTIVATION,
    T_DESEADA_ACTIVATION,
    UPPER_LEVEL_ACTIVATION
} sensor_rtd_t;

#endif
