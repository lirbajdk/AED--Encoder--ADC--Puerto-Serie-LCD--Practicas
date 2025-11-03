#ifndef ATUM_H
#define ATUM_H

#ifdef __cplusplus
extern "C" {
#endif
/*********************************************************************************************************
 *** INCLUDES GLOBALES
*********************************************************************************************************/
    
    #include <Arduino.h>
    #include "ampu.h"

/*********************************************************************************************************
    DEFINES
**********************************************************************************************************/
    
    #define T_DESEADA       set_temp
    #define UPPER_LEVEL     set_temp + 3.1415926
    #define LOWER_LEVEL     set_temp - 3.1415926

/*********************************************************************************************************
    PROTOTIPOS DE FUNCIONES GLOBALES
**********************************************************************************************************/

    void mood_atum();

    uint16_t descontador__auto_c(uint16_t h); // funcion del desconteo automatico (botón 3)
    uint16_t subidor_c(uint16_t s);           // ascendente por si se mantiene  por mas de 3 seg
    uint16_t bajador_c(uint16_t n);           // descendente si se matiene por mas de 3 segundfo

    void reductor();
    void aumentador();
    void adquisidor_temp();


/*********************************************************************************************************
    PROTOTIPOS DE ESTRUCTURAS/ENUM
**********************************************************************************************************/
#ifdef __cplusplus
}
#endif

#endif


