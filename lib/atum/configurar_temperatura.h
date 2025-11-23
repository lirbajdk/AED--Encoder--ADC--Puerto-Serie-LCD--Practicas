#ifndef CONFIGURAR_TEMPERATURA_H
#define CONFIGURAR_TEMPERATURA_H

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
        SETEO DE HYSTERESIS
    *****************************************************/
        #define HYST_INF -1
        #define HYST_SIN_DEF 0
        #define HYST_SUP 1

                #define H_SIN_SELEC 0
                #define H_I_SELEC 1 
                #define H_S_SELEC 2

    /*****************************************************
        SETEO DE ALARMAS
    *****************************************************/
        #define ALAR_INF -1
        #define ALAR_SIN_DEF 0
        #define ALAR_SUP 1

                #define A_SIN_SELEC 0
                #define A_I_SELEC 1 
                #define A_S_SELEC 2

    /*****************************************************
        SETEO DE TEMPERATURAS
    *****************************************************/
        #define TEMP_NO_DEF 0
        #define TEMP_SI_DEF 1
        
                #define A_SIN_SELEC 0
                #define A_I_SELEC 1 
                #define A_S_SELEC 2
        
        #define ENTEROS_TEMP 0 
        #define DECIMALES_TEMP 1
        #define CONFIRMADOS_TEMP 2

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



////SIGNO
        #define SIGNO_INF -1
        #define SIGNO_SUP 1


/*********************************************************************************************************
    PROTOTIPOS DE FUNCIONES GLOBALES
**********************************************************************************************************/
//    uint8_t funcion_flg_back();
//    uint8_t funcion_flg_reset(uint8_t set);


    /*****************************************************
        FUCIÓN PRINCIPAL (CONJUNTO)
    *****************************************************/
        void seteo_temp(void); 
    
        void set_modo(uint8_t m);

            /*********************************************
                CONFIGURACIÓN ESPECIFICA HYSTERESIS
            *********************************************/     
                void elegir_hyst(int8_t hyst_sup_or_inf);

            /*********************************************
                CONFIGURACIÓN ESPECIFICA ALARMAS
            *********************************************/ 
                void elegir_alar(int8_t alar_sup_or_inf);

            /*********************************************
                CONFIGURACIÓN ESPECIFICA TEMPERATURA
            *********************************************/ 
                void elegir_temp();//int8_t alar_sup_or_inf);



/*********************************************************************************************************
    PROTOTIPOS DE ESTRUCTURAS/ENUM
**********************************************************************************************************/

    typedef enum
    {
        ESPERA_ORDEN,
        SETEO_T_DESEADA,
        SETEO_HISTERESYS,
        SETEO_ALARMAS,
        MIDIENDO,
        SERIE_RS232
    } modos_set_t;



#ifdef __cplusplus
}
#endif

#endif


