#ifndef ENCODER_H
#define ENCODER_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************************************************************************************************
 ****------INCLUDES-----
*********************************************************************************************************/

    #include <Arduino.h>

/*********************************************************************************************************
 ****------DEFINES-----
*********************************************************************************************************/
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

    
    #define LIMITE_SUPERIOR_TEMPERATURA 800     // niveles para CELCIUS xd 
    #define LIMITE_INFERIOR_TEMPERATURA 0       // niveles para CELCIUS xd 
    #define LIMITE_SUPERIOR_HYSTERESIS 40       // niveles para CELCIUS xd 
    #define LIMITE_INFERIOR_HYSTERESIS 0        // niveles para CELCIUS xd 
    #define LIMITE_SUPERIOR_ALARMAS 40          // niveles para CELCIUS xd 
    #define LIMITE_INFERIOR_ALARMAS 0           // niveles para CELCIUS xd 
    #define VALOR_LIM 11                        // niveles xd 

    #define LIMITE_F_SUPERIOR_TEMPERATURA 800     // niveles para FAHRANHEIT xd 
    #define LIMITE_F_INFERIOR_TEMPERATURA 0       // niveles para FAHRANHEIT xd 
    #define LIMITE_F_SUPERIOR_HYSTERESIS 100       // niveles para FAHRANHEIT xd 
    #define LIMITE_F_INFERIOR_HYSTERESIS 0        // niveles para FAHRANHEIT xd 
    #define LIMITE_F_SUPERIOR_ALARMAS 100          // niveles para FAHRANHEIT xd 
    #define LIMITE_F_INFERIOR_ALARMAS 0           // niveles para FAHRANHEIT xd 
/*********************************************************************************************************
 ****------PROTOTIPOS DE FUNCIONES-----
*********************************************************************************************************/
    /*****************************************************
     ****------FUCNIONES Q CONFIGURAN-----
    *****************************************************/
        void encoder_init();
        void pcint_init();
        uint8_t read_encoder_pins();
        uint8_t get_ENCODER();
    
    /*****************************************************
     ****------FUCIONES DE MEMORIA-----
    *****************************************************/
        void reset_memoria(uint8_t f);
        void set_memoria(uint8_t f, uint8_t c);
        uint8_t get_memoria(uint8_t f, uint8_t c);

    /*****************************************************
     ****------FUCIONES PRINCIPALES-----
    *****************************************************/
        void encoder(uint8_t modo);
        uint8_t encoder_giro(uint8_t enco);

    /*****************************************************
     ****------FUCIONES DE SECUENCIA-----
    *****************************************************/

        void temporizador();
        void veinte_mas();
        void veinte_men();
        void descontador_auto();

    /*****************************************************
     ****------FUCIONES RELACIONADAS AL GIRO-----
    *****************************************************/
        /*************************************************
         ****------GRUPO I-----
        *************************************************/
            void sistema_reloj(int8_t a);
            uint16_t encoder_actualizar(void);
            void enco_actualizar_set(uint8_t set);

        /*************************************************
         ****------GRUPO II-----
        *************************************************/
            void sistema_sube_baja(int8_t snt_g);
            uint8_t enco_get_hyst(void);
            void enco_set_hyst(uint8_t hyst);

        /*************************************************
         ****------GRUPO III-----
        *************************************************/
            void sistema_sube_baja_alar(int8_t snt_g);
            uint8_t enco_get_alar(void);
            void enco_set_alar(uint8_t alar);        
            
        /*************************************************
         ****------GRUPO IV-----
        *************************************************/
            void sistema_sube_baja_temp(int8_t snt_g);
            int8_t enco_get_temp(void);
            void enco_set_temp(uint8_t temp);


/*********************************************************************************************************
 ****------ESTRUCTURAS/ENUMERACIONES-----
*********************************************************************************************************/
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
