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



void config_timer0()
{
    TCCR0A = 0b00000010; // modo CTC
    TIMSK0 = 0b00000010; // habilitar interrupción de comparación A
    OCR0A = 249;         //
    TCCR0B = 0b00000011; // prescaler 64
}
/*********************************************************************************************************
 ****------CONFIGURACIONES-----
*********************************************************************************************************/
    void config_IO() // display 7 seg
    {
        DDRD |= 0b11110000; // Configurar LEDs como salida //este y el de abajo son de los displays
        DDRB |= 0b00001111; // Configurar LEDs como salida //este y el de arriba son de los displays
        // set_bit(DDRB, PB1); // individual para el puntico    // este tmb es del display pero es el pin del puntito

        DDRD |= 0b00001100; // PARA EL ANODO/CATODO (dependiendo de lo tenido)
        DDRB |= 0b00110000; // PARA EL ANODO/CATODO (dependiendo de lo tenido)
    }
    
    void config_IO_lcd() // lcd xd
    {
        // DDRD &= ~0b00111100;
        // PORTD |= 0b00111100;
    }

/*********************************************************************************************************
 ****------SECUENCIA_PRINCIPAL_ENCODER-----
*********************************************************************************************************/
/*
    void modo_manual() // uint16_t numero
    {
        static boto_t boto = BOTO_SET;
        uint16_t n_button = (uint32_t)get_AD(0) * 500 / 1024;
        static uint16_t est_ant_bot = 0;
        //            static uint16_t est_ant_bot1 = 0;
        uint16_t pote = (uint32_t)get_AD(4) * 500 / 1024;

        // static uint32_t time = 0;

        switch (boto) // sistema para los botones
        {
        case BOTO_SET: // Etapa de seteo para preguntar cual boto se debe accionar
        {
            multiplex_secuen(122223, SEC_4, pote);
            //multiplex_secuen(122223, SEC_3, pote);

            if (n_button != 0 && est_ant_bot <= 10)
            {
                if (n_button != 0 && BOTON_1)
                    boto = BOTO_1;
                else if (n_button != 0 && BOTON_2)
                    boto = BOTO_2;
                // else if (n_button != 0 && BOTON_3) boto = BOTO_3; //boto = BOTO_3;
                else if (n_button != 0 && BOTON_4)
                    boto = BOTO_4;
            }
            est_ant_bot = n_button;
        }
        break;

        case BOTO_1: //-BOTÓN 1-/-BOTÓN 1-//-BOTÓN 1-//-BOTÓN 1
        {
            / *-----------------------------------------------* /
            fun_mem(CONFIG_9, n_button);
            / *-----------------------------------------------* /
            / *SI SE DESEA VOLVER O ESTRAR EN OTRA CONFIGURACIÓN    !permiso* /
            if ((n_button != 0 && BOTON_2))
                boto = BOTO_SET;
            est_ant_bot = n_button;
        }
        break;

        case BOTO_2: //-BOTÓN 2-//-BOTÓN 2-//-BOTÓN 2-//-BOTÓN 2
        {
            / *-----------------------------------------------* /
            fun_mem(CONFIG_99, n_button);
            / *-----------------------------------------------* /
            / *SI SE DESEA VOLVER O ESTRAR EN OTRA CONFIGURACIÓN* /
            if (n_button != 0 && BOTON_1)
                boto = BOTO_SET;
            est_ant_bot = n_button;
        }
        break;

        case BOTO_3: //-BOTÓN 3-//-BOTÓN 3-//-BOTÓN 3-//-BOTÓN 3
        {
            // XD me quédó libre
            multiplex(pote, DECIMAL);
            // if (n_button != 0 && BOTON_3) boto = BOTO_SET;
        }
        break;

        case BOTO_4: //-BOTÓN 4-//-BOTÓN 4-//-BOTÓN 4-//-BOTÓN 4
        {
            temporizador();

            / *SI SE DESEA VOLVER O ESTRAR EN OTRA CONFIGURACIÓN* /
            if (n_button != 0 && BOTON_1)
                boto = BOTO_SET;
        }
        break;
        }
    }
*/

/*********************************************************************************************************
 ****------SECUENCIA_MEMORIA-----
*********************************************************************************************************/
/*  
    void fun_mem(uint8_t cngrcn, uint16_t n_button) // configuración, valor del adc    // multiplex(n_button, DECIMAL);
    {
        // static uint32_t time_p = 0; // para detectar pulsación lsrga
        // static uint8_t psron_3 = 0;     // parte de la detección es mejor dicho el activador
        static uint8_t fin = 1; // flag para seguir usando el encoder sino sigo cambiando valores
        static uint16_t est_ant_bot3 = 0;
        // si presiono botón 3, avanzo por columnas
        static uint8_t col = 0;
        uint8_t num_guar = get_memoria(cngrcn, col);

        if (fin == 0)
            multiplex(num_guar, DECIMAL);

        if ((n_button != 0 && BOTON_3) && est_ant_bot3 <= 10) // && est_ant_bot3 <= 10)
        {
            fin = 0;
            // multiplex(num_guar, DECIMAL);  // mostrar valor en display
            col++;
            if (col >= MAX_MEMORIA)
            {
                col = 0;
                fin = 1;
            }
            multiplex(num_guar, DECIMAL);
            // if (get_time() >= time_p)
            //{
            //     psron_3 = 1;
            //     time_p = get_time() + SEGUN_3;
            // }else psron_3 = 0;
        }
        else if (!(n_button != 0 && BOTON_3) && fin == 1)
            encoder(cngrcn);
        // else if((n_button != 0 && BOTON_3) && (psron_3))
        //{
        //     reset_memoria(cngrcn);
        //     time_p = get_time() + SEGUN_3;
        //     multiplex(2222, DECIMAL);
        // }

        est_ant_bot3 = n_button;
    }
*/

/*********************************************************************************************************
 ****------SECUENCIA_PRINCIPAL_ADC-----
*********************************************************************************************************/

/*********************************************************************************************************
 ****------SECUENCIA_PRINCIPAL_DISPA_LCD-----
*********************************************************************************************************/   

    void lcd_control()
    {
        static int16_t numero_g = 0;
        static int16_t numero_g_ant = 0;

        static boto_t boto = BOTO_SET;
        uint16_t n_button = (uint32_t)get_AD(0) * 500 / 1024;

        static uint16_t est_ant_bot = 0;
        // static uint8_t flag_ = 0;
        // static uint8_t flag_ant = 0;
        static uint8_t flag_b3 = 0;
        static uint8_t flag_algo = 0;
        static uint8_t corriendo = 0;
        static boolean flg_parpadeo = 0;

        static uint32_t tiempo = 0;
        static uint32_t tiempo2 = 0;
        static uint32_t tiempo3 = 0;
        static uint32_t tiempo4 = 0;
        static uint32_t tiempo_timer = 0;
        static uint32_t tiempo_press = 0;
        
        // static uint8_t cnt;
        // uint16_t pote;
        // pote = (uint32_t)get_AD(1) * 500 / 1024;   

        switch (boto) // sistema para los botones
        {
            case BOTO_SET: // Etapa de seteo para preguntar cual boto se debe accionar
            {
                //mostrar alguna secuencia como para seteo bro

                if (n_button != 0 && est_ant_bot <= 10)
                {
                    if (corriendo != CORRIENDO)
                    {   
                        if (corriendo != 5)
                        {  
                            if (n_button != 0 && BOTON_1) boto = BOTO_1;
                            if (n_button != 0 && BOTON_2) boto = BOTO_2;
                        }
                    }

                    if (n_button != 0 && BOTON_3) boto = BOTO_3; //boto = BOTO_3;
                    if (n_button != 0 && BOTON_4) boto = BOTO_4;
                    flag_b3 = 0;
                }
                est_ant_bot = n_button;

                tiempo_timer = get_time() + TIME_WAIT_BOT;
                flag_algo = SET;

                if (get_time() >= tiempo && corriendo == 5)
                {                    
                    if (get_time() >= tiempo3)
                    {
                        ///////-----------------------{
                        flg_parpadeo = !flg_parpadeo;
                        ///////-----------------------}
                        if (flg_parpadeo)
                            tiempo3 = get_time() + REFRES_PAUSA_SUP;                   
                        else 
                            tiempo3 = get_time() + REFRES_PAUSA_INF;     
                    }
                    //LCD_Clear();
                    ///////------PARPADEO------{
                    LCD_SetCursor(2,0);
                    _delay_ms(2);
                    
                    if (flg_parpadeo)
                        LCD_Msg2LCD( "    PAUSADO     " );
                    else
                        LCD_Msg2LCD( "####PAUSADO#### " );
                    ///////------PARPADEO------}
                }
            }
            break;

            case BOTO_1: //-BOTÓN 1-//-SUBIRRR-//-BOTÓN 1
            {
                // *-----------------------------------------------* /
                if(get_time() >= tiempo_press && flag_algo == SET)
                {
                    numero_g++;
                    tiempo_press = get_time() + UP_PRESS_BOT; // velocidad al subir
                    flag_algo = RESET;
                }                
                
                if(numero_g >= LIM_SUPERIOR)
                    numero_g = LIM_SUPERIOR;
                // *-----------------------------------------------* /
                // *-----------------------------------------------* /
                if (get_time() >= tiempo_timer && BOTON_1) // si se mantiene por mas del tiempo definido, de esta forma aumentar mas rapido el valor
                        flag_algo = SET;

                if (n_button <= 10)
                        boto = BOTO_SET;
                // *-----------------------------------------------* /
                numero_g_ant = numero_g;
                
            }
            break;

            case BOTO_2: //-BOTÓN 2-//-BAJARRR-//-BOTÓN 2
            {
                // *-----------------------------------------------* /
                if(get_time() >= tiempo_press && flag_algo == SET)
                {
                    numero_g --;
                    tiempo_press = get_time() + DOWN_PRESS_BOT; // velocidad al subir
                    flag_algo = RESET;
                }                
                
                if(numero_g <= LIM_INFERIOR)
                    numero_g = LIM_INFERIOR;
                // *-----------------------------------------------* /
                // *-----------------------------------------------* /
                if (get_time() >= tiempo_timer && BOTON_2) // si se mantiene por mas del tiempo definido, de esta forma aumentar mas rapido el valor
                        flag_algo = SET;

                if (n_button <= 10)
                        boto = BOTO_SET;
                // *-----------------------------------------------* /   
                numero_g_ant = numero_g;
            }
            break;

            case BOTO_3: //-BOTÓN 3-//-EMPEZAR_PAUSAR-//-BOTÓN 3
            {
                //////////////////////////////////////////////////
                //-------INICIO-------BAJADA-------INICIO-------//
                flag_b3 ++;
                corriendo = CORRIENDO;

                if (get_time() >= tiempo2 && numero_g != FIN_CONTEO)
                {
                    numero_g --;
                    tiempo2 = get_time() + DESCUENTO; // velocidad al contar   
                    tiempo4 = get_time() + TIEMPO_FIN;   
                }
                //---------FIN--------BAJADA--------FIN---------//
                //////////////////////////////////////////////////
                //------INICIO------CONTEO = 0------INICIO------//
                if (numero_g == FIN_CONTEO)
                {
                    corriendo = FIN;

                    if (get_time() >= tiempo3)
                    {
                        ///////-----------------------{
                        flg_parpadeo = !flg_parpadeo;
                        ///////-----------------------}
                        if (flg_parpadeo)
                            tiempo3 = get_time() + REFRES_PAUSA_SUP;                   
                        else 
                            tiempo3 = get_time() + REFRES_PAUSA_INF;
                    }
                    ///////------PARPADEO------{
                    if (flg_parpadeo)
                    {   
                        LCD_SetCursor(1,0);
                        _delay_ms(2);
                        LCD_Msg2LCD( "   FINALIZADO    " );
                        
                        LCD_SetCursor(2,0);
                        _delay_ms(2);
                        LCD_Msg2LCD( " TERMINADO 0000  " );
                    }
                    else
                    {
                        LCD_SetCursor(1,0);
                        _delay_ms(2);
                        LCD_Msg2LCD( "###FINALIZADO### " );
                        
                        LCD_SetCursor(2,0);
                        _delay_ms(2);
                        LCD_Msg2LCD( "#TERMINADO 0000# " );
                    }
                    ///////------PARPADEO------}
                    if(get_time() >= tiempo4)
                    {
                        boto = BOTO_SET;
                        numero_g = numero_g_ant; // o RESET
                        corriendo = RESET;
                    }
                }
                
                //-------FIN--------CONTEO = 0--------FIN-------//
                //////////////////////////////////////////////////
                //---------------------PAUSA--------------------//
                if (n_button != 0 && est_ant_bot <= 10)
                {   if (n_button != 0 && BOTON_3 && flag_b3 >= 2)   
                    {
                        boto = BOTO_SET;                                                
                        corriendo = 5; 
                    }
                }
                est_ant_bot = n_button;
            }
            break;

            case BOTO_4: //-BOTÓN 4-//-RESETEAR-//-BOTÓN 4
            {
                numero_g = RESET; // o mostrar el anterior poniendo, numero_g_ant
                corriendo = RESET;
                if (get_time() >= tiempo2)
                {
                    boto = BOTO_SET;
                    tiempo2 = get_time() + MUXomg;
                }
                


            }
            break;
        }

///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
/*
        if (get_time() >= tiempo2 && numero_g != 0)
        {
            numero_g --;
            tiempo2 = get_time() + 1;   
        }

            if(numero_g <= 0)
            {
                LCD_Clear();
                LCD_SetCursor(1,0);
                _delay_ms(2);
                LCD_Msg2LCD( "omg");
            }*/
        uint16_t pote = (uint32_t)get_AD(1) * 500 / 1024;

        //----*********---------MUESTREO_INICIO---------*********----//
        if (get_time() >= tiempo && corriendo != FIN)//&& (numero_g == 0 && corriendo == 1))
        {
            #if PUNTO_ESTADO == DMM

            /*LECTOR POTE*/
            char str[20];
            memset(str,0,sizeof(str));
            sprintf(&str[0], " Pote: %d             ", pote );

            #elif PUNTO_ESTADO == CONTADOR_SEGUNDOS

                LCD_SetCursor(2,0);
                _delay_ms(2);
                // LCD_Msg2LCD( &str[0] );
                if (corriendo != 5 && corriendo != 1)
                    LCD_Msg2LCD("----DETENIDO----  ");
                
                if(corriendo == 1)
                {
                    if (get_time() >= tiempo3)
                    {
                        ///////-----------------------{
                        flg_parpadeo = !flg_parpadeo;
                        ///////-----------------------}
                        if (flg_parpadeo)
                            tiempo3 = get_time() + REFRES_CORRIENDO_SUP;                   
                        else 
                            tiempo3 = get_time() + REFRES_CORRIENDO_INF;     
                    }
                    //LCD_Clear();
                    ///////------PARPADEO------{
                    if (flg_parpadeo)
                        LCD_Msg2LCD( "   CORRIENDO    " );
                    else
                        LCD_Msg2LCD( "###CORRIENDO### " );
                    ///////------PARPADEO------}
                }
                

            // LCD_Desp2Izq(2);   // anda desplazamiento
            /*CONTADOR*/
            char str_cnt[20];
            memset(str_cnt,0,sizeof(str_cnt));
            sprintf(&str_cnt[0], " TIMER: %d s     ", numero_g );

            LCD_SetCursor(1,0);
            _delay_ms(2);
            LCD_Msg2LCD( &str_cnt[0] );
        
            #endif

            tiempo = get_time() + MUXomg;   
        }
    }

    




/*********************************************************************************************************
 ****------MODO_PRINCIPAL-----
*********************************************************************************************************/   

//------SECUENCIA-----//
    modo_t modo = MANUAL;
    odom_t mode = MODE_PA_LCD;

//--------MODO--------//
    void mood()
    {
        switch (mode)
        {
        case MODE_DISPA_7SEG:
            modo_manual();
            break;    

        case MODE_ADC:
            modo_manual();
            break;    

        case MODE_ENCODER:
            modo_manual();        
            break;

        case MODE_DISPA_LCD:
            lcd_control();

            break;
        }
        // modo_manual();

        select_ADC_ch(0);
    }
