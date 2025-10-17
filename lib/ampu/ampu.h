#ifndef AMPU_H
#define AMPU_H

#ifdef __cplusplus
extern "C" {
#endif
/*********************************************************************************************************
 *** INCLUDES GLOBALES
*********************************************************************************************************/
    
    #include <Arduino.h>

/*********************************************************************************************************
    DEFINES
**********************************************************************************************************/
    //-----DEBOUNCING-----//
        #define APRETADO 0
        #define SUELTO 1
    //--------------------//
        #define set_bit(SFR, bit) SFR |= (1 << bit)         // bit en 1
        #define clear_bit(SFR, bit) SFR &= ~(1 << bit)      // bit en 0
        #define read_bit(SFR, bit)   ((SFR >> bit) & 0x01)  // leer bit
        #define reverse_bit(SFR, bit) (SFR ^= (1 << bit))    // invertir bit
    //--------------------//
        #define CERO 0
        #define SEGUN_3 3000

    //-----RANGO DE LAS DE TENSIONES-----//
        /*---TENSIÓN _1 / BOTÓN _1---*/
            #define RAN_MIN_1 115 + 8
            #define RAN_MAX_1 115 - 8

            #define BOTON_1 ((n_button <= RAN_MIN_1) && (n_button >= RAN_MAX_1))

        /*---TENSIÓN _2 / BOTÓN _2---*/
            #define RAN_MIN_2 247 + 8
            #define RAN_MAX_2 247 - 8

            #define BOTON_2 ((n_button <= RAN_MIN_2) && (n_button >= RAN_MAX_2))

        /*---TENSIÓN _3 / BOTÓN _3---*/
            #define RAN_MIN_3 156 + 8
            #define RAN_MAX_3 156 - 8

            #define BOTON_3 ((n_button <= RAN_MIN_3) && (n_button >= RAN_MAX_3))

        /*---TENSIÓN _4 / BOTÓN _4---*/
            #define RAN_MIN_4 86 + 8
            #define RAN_MAX_4 86 - 8

            #define BOTON_4 ((n_button <= RAN_MIN_4) && (n_button >= RAN_MAX_4))

        // #define DECIMAL 10
        // #define BINARIO 2

    //-----VELOCIDADES-----//
        /*---volocidad despues de manteenr aprendado el botón de subir digito---*/
            #define SPEED_UP 50   

        /*---velocidad despues de manteener apreatdo el bhotón de bajar digito---*/
            #define SPEED_DOWN 50 

        /*---velocidad del descuento---*/
            #define SPEED_DES 50  
    /////////////////////////
#define BOT111 ((PIND >> PD2) & 0x01)
#define BOT222 ((PIND >> PD3) & 0x01)
#define BOT333 ((PIND >> PD4) & 0x01)
#define BOT444 ((PIND >> PD5) & 0x01)

/*********************************************************************************************************
    PROTOTIPOS DE FUNCIONES GLOBALES
**********************************************************************************************************/
    void config_timer0();
    void config_IO();

    void fun_mem(uint8_t b, uint16_t a);

    void modo_manual(void);     // uint16_t numero //MODO NURMALINUSS DE SESTOOO
    void modo_automatico(void);     // uint16_t numero //MODO NURMALINUSS DE SESTOOO

    void mood(void);

    void veinte_men(void);      // uint16_t a
    void veinte_mas(void);      // uint16_t a

    void descontador__auto(void); // funcion del desconteo automatico (botón 3)
    void subidor(void);           // ascendente por si se mantiene  por mas de 3 seg
    void bajador(void);           // descendente si se matiene por mas de 3 segundfo



    void lcd_control();
    void config_IO_lcd();



/*********************************************************************************************************
    PROTOTIPOS DE ESTRUCTURAS/ENUM
**********************************************************************************************************/
    ////////////////////////
    //--------MODO--------//
        typedef enum
        {
            MANUAL,
            AUTOMATICO
        } modo_t;
    //--------MODO--------//
    ////////////////////////
    //--------------------//
        typedef enum
        {
            BOTO_1,
            BOTO_2,
            BOTO_3,
            BOTO_4,
            BOTO_SET
        }boto_t;
    //--------------------//
    ////////////////////////
    //----CONFIGURACÓN----//
        typedef enum
        {
            CONFIG_9,
            CONFIG_99,
            CONFIG_CUENTA
        } config_t;
    //----CONFIGURACÓN----//
    ////////////////////////
    //--------------------//
    //--------ODOM--------//
        typedef enum
        {
            MODE_DISPA_7SEG,
            MODE_ADC,
            MODE_ENCODER,
            MODE_DISPA_LCD
        } odom_t;
    //--------ODOM--------//
    ////////////////////////
    //--------------------//
    //------COMANDOS------//
        typedef enum
        {
            LIMPIAR_LCD,
            ESCRIBIR_LCD,
            DESPLAZAR_LCD,
            CASA_LCD

        } comando_t;
    //------COMANDOS------//
    ////////////////////////
    //------COMANDOS------//
    typedef enum
    {
        BOT_ARRIBA, // parte del seteo para arriba
        BOT_ABAJO,  // parte del seteo pa abajo
        ON,         // etapa donde empeiza a contar :C
        OFF         // etapa de seteo mas bien
    } state_bot_t;
    typedef enum
    {
        BOT_1,
        BOT_2
    } state_type_bot;

#ifdef __cplusplus
}
#endif

#endif