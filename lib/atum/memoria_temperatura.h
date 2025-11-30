#ifndef MEMORIA_TEMPERATURA_H
#define MEMORIA_TEMPERATURA_H

#ifdef __cplusplus
extern "C" {
#endif
/*********************************************************************************************************
 *** INCLUDES GLOBALES
*********************************************************************************************************/
    
    #include <Arduino.h>
    #include "ampu.h"
    #include "atum.h"

    // #include "ver_temperatura.h"

/*********************************************************************************************************
 *** DEFINES
**********************************************************************************************************/
    // #define T_DESEADA       30
    /*****************************************************
        MEMORIAS BROOOOOO
    *****************************************************/
        #define MEMORIA_TEMP    0
                #define ENTERO      0
                #define DECIMAL_T     1 

        #define MEMORIA_HYST    1 
        #define MEMORIA_ALAR    2 
                #define INFERIOR    0
                #define SUPERIOR    1


/*********************************************************************************************************
    PROTOTIPOS DE FUNCIONES GLOBALES
**********************************************************************************************************/
            void set_memoria_temp(uint8_t fila, uint8_t columna, uint16_t new_val);
            uint16_t get_memoria_temp(uint16_t fila, uint16_t columna);

    /*****************************************************
        SISTMEA DE UNIDAD
    *****************************************************/
        void unit_system();

        void conversor_cels_fahr(uint16_t tempC, uint8_t fila, uint8_t columna);
        void conversor_fahr_cels(uint16_t tempF, uint8_t fila, uint8_t columna);

            void conversor_fahr_cels_temp(uint16_t tempF);
            void conversor_cels_fahr_temp(uint16_t tempC);



/*********************************************************************************************************
    PROTOTIPOS DE ESTRUCTURAS/ENUM
**********************************************************************************************************/

    typedef enum{
        CELSIUS,
        FAHRANHEIT
    }unit_t;
    
        void set_unit_system(unit_t new_val);
        unit_t get_unit_system();

#ifdef __cplusplus
}
#endif

#endif



