
/*********************************************************************************************************
 ****------INCLUDES-----
*********************************************************************************************************/
    #include "memoria_temperatura.h"
    #include "ampu.h"
    #include "dispa.h"
    #include "timer.h"
    #include "adc.h"
    #include "encoder.h"
    #include "driver_lcd.h"
    #include "manjo_lcd.h"
    #include "stdio.h"
    #include "stdlib.h"
    #include <util/delay.h>
    #include "atum.h"
    #include "promm.h"

/*********************************************************************************************************
 ****------DEFINES-----
*********************************************************************************************************/
    #define CALOVENTOR    PD2
    #define VENTILADOR    PD3
    #define ALARMA        PC6

/*****************************************************************************************************
 ****------MEMORIA-----
*****************************************************************************************************/ 
        /***************************************************
            SISTEMA DE MEMORIA (inicialmente con un default)
        ***************************************************/
            static uint8_t memoria_set[3][4] =
            {                    
                {28, 1, 0 , 0}, //~ TEMPWERATURA
                {24, 32, 0, 0}, //~ HYSTERESIS
                {26, 30, 0 ,0}  //~ ALARMAS
            };


        /***************************************************
            SISTEMA DE MEMORIA (inicialmente con un default)
        ***************************************************/
            uint8_t get_memoria_temp(uint8_t fila, uint8_t columna)
            {                    
                return memoria_set[fila][columna]; 
            }

            void set_memoria_temp(uint8_t fila, uint8_t columna, uint8_t new_val)
            {                    
                memoria_set[fila][columna] = new_val;
            }















