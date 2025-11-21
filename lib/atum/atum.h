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
 *** DEFINES
**********************************************************************************************************/
    // #define T_DESEADA       30
    #define UPPER_LEVEL     set_temp + 3.1415926
    #define LOWER_LEVEL     set_temp - 3.1415926
    #define casa 10
    
    /*****************************************************
        p/los diferentes estados de la bandera del tiempo
    *****************************************************/
        #define BLOQUEADO 0 
        #define PREPARARSE 1
        #define DESBLOQUEADO 2
        #define FUNCIONANDO 3

    /*****************************************************
        TIEMPOS DE ESPERA
    *****************************************************/
        #define LECTURA_P_SETEO // lectura para el seteo xd

    /*****************************************************
        FLAGS DE ESPERA
    *****************************************************/
        #define SI 1 
        #define NO 0 

    /*****************************************************
        FLAGS DE ALGO QSY
    *****************************************************/
        #define CARGA 2 
        #define MODO_MEDICION 0 
        #define MODO_CONFIGURAR 1
        #define MODO_ELEGIDO 3
        #define MODO_SIN_ELEGIR 4

            #define F_SIN_ELECCION 0 
            #define F_CONFIGURANDO 1 
            #define F_MIDIENDO 2  

        #define SIN_SETEAR 0
        #define SETEADO 1

    /*****************************************************
        FLAGS DE ALGO QSY
    *****************************************************/
        #define GIRO_DER 0
        #define GIRO_IZQ 1

            /***************************
                SETEO TEMP
            ***************************/
                #define CNT_TEMP_1 0
                #define CNT_TEMP_2 1
                // #define CNT_TEMP_3 2
                // #define CNT_TEMP_4 3
            /***************************
                SETEO HYST
            ***************************/
                #define CNT_HYST_1 2
                #define CNT_HYST_2 3
                // #define CNT_HYST_3 5
                // #define CNT_HYST_4 7
            /***************************
                SETEO ALARMA
            ***************************/
                #define CNT_ALAR_1 4
                #define CNT_ALAR_2 5
                // #define CNT_ALAR_3 8
                // #define CNT_ALAR_4 11
            /***************************
                IR PA TRAS
            ***************************/          
                #define CNT_BACK_1 6
                #define CNT_BACK_2 7
                // #define CNT_BACK_3 11
                // #define CNT_BACK_4 15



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
    /*****************************************************
        FUCIÓN INICIAL
    *****************************************************/
        void mood_atum();

    /*****************************************************
        FUCIÓN PRINCIPAL (CONJUNTO)
    *****************************************************/
        void seteo_temp(void); 

    /*****************************************************
        FUCIONES DE SECUENCIA (actualmente inactivas)
    *****************************************************/
        uint16_t descontador__auto_c(uint16_t h); // funcion del desconteo automatico (botón 3)
        uint16_t subidor_c(uint16_t s);           // ascendente por si se mantiene  por mas de 3 seg
        uint16_t bajador_c(uint16_t n);           // descendente si se matiene por mas de 3 segundfo

        void reductor();
        void aumentador();

    /*****************************************************
        FUCIONES MEDICIÓN TEMPERATURA
    *****************************************************/
        void adquisidor_temp();
        float calcular_temperatura(void);
        
        uint8_t viajar_memoria(int8_t fila, int8_t columna);

    /*****************************************************
        FUCIONES SETEO
    *****************************************************/
        uint16_t desired_temperature();//uint16_t n);

        void my_dtostrf(float val, char *buf);
        /*************************************************
            FUCIONES CONFIGURACIONES
        *************************************************/
            /*********************************************
                CONFIGURACIÓN GENERAL DE TEMP,HYST,ALARMA
            *********************************************/    
                void elegir_c_enco(void);

            /*********************************************
                CONFIGURACIÓN ESPECIFICA 
            *********************************************/ 
                // void elegir_temp(void);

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

    /*****************************************************
        FUCIONES DE PRUEBA
    *****************************************************/
        void mostrar_numero_LCD(void);
        int8_t feed_back(int8_t dato);


/*********************************************************************************************************
    PROTOTIPOS DE ESTRUCTURAS/ENUM
**********************************************************************************************************/

    typedef enum
    {
        BOTOT_1,
        BOTOT_2,
        BOTOT_3,
        BOTOT_4,
        BOTOT_SET
    }bototemp_t;

    typedef enum
    {
        ESPERA_ORDEN,
        SETEO_T_DESEADA,
        SETEO_HISTERESYS,
        SETEO_ALARMAS,
        MIDIENDO,
        SERIE_RS232
    } modos_set_t;

        // extern modos_set_t modo_seteo = ESPERA_ORDEN;

    typedef enum
    {
        T_DESEADA_ACTIVATION, 
        UPPER_LEVEL_ACTIVATION,  
        LOWER_LEVEL_ACTIVATION                  
    } sensor_rtd_t;    
    
    typedef enum
    {
        CHAR_DMM, 
        CHAR_SETEO_TEMP,  
        CHAR_BOTON_1,
        CHAR_BOTON_2,
        CHAR_BOTON_3,
        CHAR_BOTON_4

    } person_char_t;




#ifdef __cplusplus
}
#endif

#endif


