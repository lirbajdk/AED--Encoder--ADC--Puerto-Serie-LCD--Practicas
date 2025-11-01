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
        #define reverse_bit(SFR, bit) (SFR ^= (1 << bit))   // invertir bit
    //--------------------//
        #define CERO 0                      // cero :v xD
        #define RESET 0                     // resetear valor a 0
        #define SET 1                       // resetear valor a 0
        #define SEGUN_3 3000                // 3 segundos :v
        #define FIN 4                       // estado de finalizado de la cuenta
        #define TIEMPO_FIN 5000             // tiempo de titileo al finalizar la cuenta (el aviso)
        #define TIME_WAIT_BOT 2000          // tiempo de espera del botón para ver si seguir aumentando

        #define UP_PRESS_BOT 100            // velocidad al subir
        #define DOWN_PRESS_BOT 100          // velocidad al bajar
        #define DESCUENTO 50                // velocidad al contar
        #define FIN_CONTEO 0                // el otro estado de la cuenta finalizada (es para otra variable qe anda con otro rango, supongo...)

        #define CORRIENDO 1
        #define STOP_AFTER_T_RUN 5          // al presionar el botón 3 por segunda vez, es decir que estaba corirendo y lo pausé con el 2do pulso
        #define PASO_FLAG 2                 // esta es la flag que justamente sigue la cantidad de pulsos del botón 3 para indicar si se presionó una vez (hacerlo andar) o dos veces (pausar) 

        #define LIM_SUPERIOR 9999
        #define LIM_INFERIOR 0


        #define REFRES_PAUSA_INF 500            // tiempo / velocidad de muestreo de las palabras en pausa
        #define REFRES_PAUSA_SUP 500            // tiempo / velocidad de muestreo de las palabras en pausa
        #define REFRES_ 2
        #define REFRES_CORRIENDO_SUP 100   // 
        #define REFRES_CORRIENDO_INF 500   // 
        
        #define REFRES_FIN_CONTEO_SUP 100   
        #define REFRES_FIN_CONTEO_INF 100

        #define RESET_PCMN_SUP 450   
        #define RESET_PCMN_INF 450


        #define MUXomg 1

        #define DISTINTO_A !=

    //-----PUNTO-----//
        #define DMM 0
        #define CONTADOR_SEGUNDOS 1

        #define PUNTO_ESTADO CONTADOR_SEGUNDOS
            // si cambio al modo de DMM debo igualar BARRA a BARRA ACTIVADA
    //-----PUNTO-----//
        #define BARRA_DESACTIVADA 0
        #define BARRA_ACTIVADA 1
        
        #define BARRA BARRA_ACTIVADA

    //-----PUNTO-----//
        #define INX 3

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
            #define SUELTO_RAN 10   // indica que el botón con la lectura del ADC está suelto 

            #define AUMENTAR ++;
            #define DISMINUIR --;
            #define TEMPORIZADOR --;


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
    void percent_bar(uint16_t percent); 

    void modo_manual(void);     // uint16_t numero //MODO NURMALINUSS DE SESTOOO
    void modo_automatico(void);     // uint16_t numero //MODO NURMALINUSS DE SESTOOO

    void mood(void);

    void lcd_control();    
    void config_IO_lcd();

    void sampling_V_gra(uint32_t tiempo, uint8_t corriendo);
    void sampling_counter(int16_t n, uint32_t t, uint32_t t3, uint8_t crrnd, boolean flg_prpd, uint8_t fl);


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