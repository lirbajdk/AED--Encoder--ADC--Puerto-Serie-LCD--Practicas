/*********************************************************************************************************
 ****------INCLUDES-----
*********************************************************************************************************/
    #include <Arduino.h>
    #include "ampu.h"
    #include "promm.h"

/*********************************************************************************************************
 ****------DEFINES DE LA MEDIA MOVIL-----
*********************************************************************************************************/
    #define ALPHA 0.8 // Cantidad de muestras para el promedio
    #define ADC_COPY_SUP copia_medida + 100
    #define ADC_COPY_INF copia_medida - 100 

/*********************************************************************************************************
 ****------MEDIA MOIL-----
*********************************************************************************************************/
    uint16_t media_movil(uint16_t adc_medida) {
        static uint16_t copia_medida;
        static float filtrado = 0;

        filtrado = filtrado + ALPHA * ((float)adc_medida - filtrado);

        if (adc_medida < copia_medida + 100 && adc_medida > copia_medida - 100)
        {
            return copia_medida;
        }else{
            return (uint16_t)filtrado;
            copia_medida = adc_medida;
        }
    }

/*********************************************************************************************************
 ****------DEFINES DEL POROMEDIO MOVIL-----
*********************************************************************************************************/
            #define N_SAMPLES 8    // Número de muestras para promedio móvil

/*********************************************************************************************************
 ****------PROMEDIO MOVIL-----
*********************************************************************************************************/
    float promedio_movil(float nuevo_valor) 
    {
        // Buffer para promedio móvil
        static float adc_buffer[N_SAMPLES] = {0};
        static uint8_t buffer_index = 0;
        static uint8_t buffer_full = 0;
        adc_buffer[buffer_index] = nuevo_valor;
        buffer_index = (buffer_index + 1) % N_SAMPLES;

        if (buffer_index == 0) {
            buffer_full = 1;
        }

        float suma = 0.0;
        uint8_t count = buffer_full ? N_SAMPLES : buffer_index;

        for (uint8_t i = 0; i < count; i++) {
            suma += adc_buffer[i];
        }

        return suma / count;    
    }


    