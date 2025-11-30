#ifndef VER_TEMPERATURA_H
#define VER_TEMPERATURA_H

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
            /***************************
                VISUALIZAR 1
            ***************************/
                #define VER1 0
                #define VER2 1
                // #define CNT_TEMP_3 2
                // #define CNT_TEMP_4 3
            /***************************
                VISUALIZAR 2
            ***************************/
                #define VER3 2
                #define VER4 3
                // #define CNT_HYST_3 5
                // #define CNT_HYST_4 7
            /***************************
                VISUALIZAR 3
            ***************************/
                #define VER5 4
                #define VER6 5
                // #define CNT_ALAR_3 8
                // #define CNT_ALAR_4 11
            /***************************
                VISUALIZAR 4
            ***************************/          
                #define VER7 6
                #define VER8 7
                // #define CNT_BACK_3 11
                // #define CNT_BACK_4 15
        #define SI_CELSIUS if(unidad_temp == CELSIUS)
        #define SI_FAHRANHEIT else if(unidad_temp == FAHRANHEIT)

/*********************************************************************************************************
    PROTOTIPOS DE FUNCIONES GLOBALES
**********************************************************************************************************/
    /*****************************************************
        FUCIONES MEDICIÓN TEMPERATURA
    *****************************************************/
        void adquisidor_temp();
        void ver_parametros(uint16_t pt100);

        uint16_t calcular_temperatura();
        
        uint8_t viajar_memoria(int8_t fila, int8_t columna);
    
    uint8_t funcion_flg_back();
    void funcion_flg_reset(uint8_t set);



/*********************************************************************************************************
    PROTOTIPOS DE ESTRUCTURAS/ENUM
**********************************************************************************************************/

   


#ifdef __cplusplus
}
#endif

#endif


