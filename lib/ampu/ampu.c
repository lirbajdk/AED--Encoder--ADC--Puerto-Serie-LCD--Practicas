/*********************************************************************************************************
 ****------INCLUDES-----
*********************************************************************************************************/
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
    // #include "atum.h"
    #include "promm.h"

/*********************************************************************************************************
 ****------CONFIGURACIONES-----
*********************************************************************************************************/
    /*****************************************************
     ****------TIMER_0-----
    *****************************************************/
        void config_timer0()
        {

            TCCR0A = 0;                // El registro de control A queda todo en 0
            TCCR0B = 0;                // El registro de control B queda todo en 0
  
            TCCR0A = 0b00000010; // modo CTC 
            TCCR0B = 0b00000011; 
            
            TIMSK0 = 0b00000010; // habilitar interrupción de comparación A
            OCR0A = 249;         //para (1 mseg) de retardo//249
        }
    /*****************************************************
     ****------PUERTOS-----
    *****************************************************/
        void config_IO() // display 7 seg
        {
            // DDRD |= 0b11110000; // Configurar LEDs como salida //este y el de abajo son de los displays
            // DDRB |= 0b00001111; // Configurar LEDs como salida //este y el de arriba son de los displays
            // set_bit(DDRB, PB1); // individual para el puntico    // este tmb es del display pero es el pin del puntito

            // DDRD |= 0b00001100; // PARA EL ANODO/CATODO (dependiendo de lo tenido)
            // DDRB |= 0b00110000; // PARA EL ANODO/CATODO (dependiendo de lo tenido)
        }

        void config_IO_lcd() // lcd xd
        {
            // Configurar salidas
            set_bit(DDRD, PD2);
            set_bit(DDRD, PD3);
            set_bit(DDRC, PC6);
                
            // Inicializar en bajo
            reset_bit(PORTD, PD2);
            reset_bit(PORTD, PD3);
            reset_bit(PORTC, PC6);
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

    /*****************************************************
     ****------SECUENCIA_MEMORIA-----
    *****************************************************/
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
    /*****************************************************
     *** CONTROL/SECUENCIAS-CONTADOR LCD
    *****************************************************/    
        void lcd_control()
        {
            static uint8_t corriendo = 0;
            static uint32_t tiempo = 0;
            
            
            #if PUNTO_ESTADO == CONTADOR_SEGUNDOS

            static int16_t numero_g = 0;
            static int16_t numero_g_ant = 0;
            
            static boto_t boto = BOTO_SET;
            uint16_t n_button = (uint32_t)get_AD(0) * 500 / 1024;


            static uint16_t est_ant_bot = 0;
            // static uint8_t flag_ = 0;
            // static uint8_t flag_ant = 0;
            static uint8_t flag_b3 = 0;
            static uint8_t flag_algo = 0;
            static uint8_t flag_espe_timer = 1;
            static boolean flg_parpadeo = 0;

            // static uint32_t tiempo2 = 0;
            static uint32_t tiempo3 = 0;
            static uint32_t tiempo4 = 0;
            static uint32_t tiempo_timer = 0;
            static uint32_t tiempo_press = 0;


            switch (boto) // sistema para los botones
            {
        /***********************************************************
        ---Etapa de seteo para preguntar cual boto se debe accionar---
        ***********************************************************/
                case BOTO_SET: // Etapa de seteo para preguntar cual boto se debe accionar
                {
                    //mostrar alguna secuencia como para seteo bro
                    ///////------------------------------------------------
                        ///////------------
                    ///////------------------------------------------------
                        if (n_button != APRETADO && est_ant_bot <= SUELTO_RAN)
                        {
                            if (corriendo != CORRIENDO)
                            {   
                                if (corriendo != STOP_AFTER_T_RUN)
                                {  
                                    if (n_button != APRETADO && BOTON_1) boto = BOTO_1;
                                    if (n_button != APRETADO && BOTON_2) boto = BOTO_2;
                                }
                            }

                            if (n_button != APRETADO && BOTON_3) boto = BOTO_3; //boto = BOTO_3;
                            if (n_button != APRETADO && BOTON_4) boto = BOTO_4;

                            flag_b3 = RESET;
                        }est_ant_bot = n_button;

                        tiempo_timer = get_time() + TIME_WAIT_BOT;
                        flag_algo = SET;
                    ///////------------------------------------------------
                        ///////------------
                    ///////------------------------------------------------
                        if (get_time() >= tiempo && corriendo == STOP_AFTER_T_RUN)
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
                    ///////------------------------------------------------
                        ///////------------
                    ///////------------------------------------------------
                }
                break;

        /***********************************************************
        ---BOTÓN_1---BOTÓN_1---BOTÓN_1---BOTÓN_1---BOTÓN_1---BOTÓN_1---
        ***********************************************************/
                case BOTO_1: //-BOTÓN 1-//-SUBIRRR-//-BOTÓN 1
                {
                    // *-----------------------------------------------* /
                    if(get_time() >= tiempo_press && flag_algo == SET)
                    {
                        numero_g AUMENTAR
                        tiempo_press = get_time() + UP_PRESS_BOT; // velocidad al subir
                        flag_algo = RESET;
                    }                
                    
                    if(numero_g >= LIM_SUPERIOR)
                        numero_g = LIM_SUPERIOR;
                    // *-----------------------------------------------* /
                    // *-----------------------------------------------* /
                    if (get_time() >= tiempo_timer && BOTON_1) // si se mantiene por mas del tiempo definido, de esta forma aumentar mas rapido el valor
                            flag_algo = SET;

                    if (n_button <= SUELTO_RAN)
                            boto = BOTO_SET;
                    // *-----------------------------------------------* /
                    numero_g_ant = numero_g;
                    
                }
                break;

        /***********************************************************
        ---BOTÓN_2---BOTÓN_2---BOTÓN_2---BOTÓN_2---BOTÓN_2---BOTÓN_2---
        ***********************************************************/
                case BOTO_2: //-BOTÓN 2-//-BAJARRR-//-BOTÓN 2
                {
                    // *-----------------------------------------------* /
                    if(get_time() >= tiempo_press && flag_algo == SET)
                    {
                        numero_g DISMINUIR;
                        tiempo_press = get_time() + DOWN_PRESS_BOT; // velocidad al subir
                        flag_algo = RESET;
                    }                
                    
                    if(numero_g <= LIM_INFERIOR)
                        numero_g = LIM_INFERIOR;
                    // *-----------------------------------------------* /
                    // *-----------------------------------------------* /
                    if (get_time() >= tiempo_timer && BOTON_2) // si se mantiene por mas del tiempo definido, de esta forma aumentar mas rapido el valor
                            flag_algo = SET;

                    if (n_button <= SUELTO_RAN)
                            boto = BOTO_SET;
                    // *-----------------------------------------------* /   
                    numero_g_ant = numero_g;
                }
                break;

        /***********************************************************
        ---BOTÓN_3---BOTÓN_3---BOTÓN_3---BOTÓN_3---BOTÓN_3---BOTÓN_3---
        ***********************************************************/
                case BOTO_3: //-BOTÓN 3-//-EMPEZAR_PAUSAR-//-BOTÓN 3
                {
                    //////////////////////////////////////////////////
                    //-------INICIO-------BAJADA-------INICIO-------//
                    flag_b3 ++;
                    corriendo = CORRIENDO;

                    if (get_time() >= tiempo_press && numero_g != FIN_CONTEO)
                    {
                        numero_g TEMPORIZADOR
                        tiempo_press = get_time() + DESCUENTO; // velocidad al contar   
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
                        switch (flg_parpadeo)
                        {
                        case 1: // SECUENCIA DE PARPADEO TERMINADO
                            LCD_SetCursor(1,0);
                            _delay_ms(2);
                            LCD_Msg2LCD( "   FINALIZADO    " );
                            
                            LCD_SetCursor(2,0);
                            _delay_ms(2);
                            LCD_Msg2LCD( " TERMINADO 0000  " );
                        
                            break;
                        
                        case 0: // SECUENCIA DE PARPADEO TERMINADO
                            LCD_SetCursor(1,0);
                            _delay_ms(2);
                            LCD_Msg2LCD( "###FINALIZADO### " );
                            
                            LCD_SetCursor(2,0);
                            _delay_ms(2);
                            LCD_Msg2LCD( "#TERMINADO 0000# " );
                        
                            break;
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
                    if (n_button != APRETADO && est_ant_bot <= SUELTO_RAN && corriendo != FIN)
                    {   if (n_button != APRETADO && BOTON_3 && flag_b3 >= PASO_FLAG)   
                        {
                            boto = BOTO_SET;                                                
                            corriendo = STOP_AFTER_T_RUN; 
                        }
                    }
                    est_ant_bot = n_button;
                }
                break;

        /***********************************************************
        ---BOTÓN_4---BOTÓN_4---BOTÓN_4---BOTÓN_4---BOTÓN_4---BOTÓN_4---
        ***********************************************************/
                case BOTO_4: //-BOTÓN 4-//-RESETEAR-//-BOTÓN 4
                {
                    static uint8_t cnt_pcman1 = 0; 
                    static uint8_t cnt_pcman2 = 0;

                    static uint8_t cnt_fntm1 = 0; 
                    static uint8_t cnt_fntm2 = 0; 

                        flag_espe_timer = 0;
                    
                    if (get_time() >= tiempo3)
                    {
                        cnt_pcman1 ++;
                        if(cnt_pcman1 >= 5) cnt_fntm1++;

                        tiempo3 = get_time() + 100;


                            ///////-----------------------{
                            flg_parpadeo = !flg_parpadeo;
                            ///////-----------------------}
                            if (flg_parpadeo)
                                tiempo3 = get_time() + RESET_PCMN_SUP;                   
                            else 
                                tiempo3 = get_time() + RESET_PCMN_INF;
                    }

                        ///////------PARPADEO------{
                        switch (flg_parpadeo)
                        {
                        case 1: // SECUENCIA DE PARPADEO TERMINADO
                            LCD_SetCursor(1,cnt_pcman1);
                            _delay_ms(2);
                            LCD_Char2LCD(0x04);

                            break;
                        
                        case 0: // SECUENCIA DE PARPADEO TERMINADO
                            LCD_SetCursor(1,cnt_pcman1);
                            _delay_ms(2);
                            LCD_Char2LCD(0x03);
                            
                            break;
                        }
                        ///----
                        cnt_pcman2 = cnt_pcman1-1; 
                            LCD_SetCursor(1,cnt_pcman2);
                            _delay_ms(2);
                            LCD_Msg2LCD(" ");
                        ///////------PARPADEO------{
                        if(cnt_pcman1 >= 5)
                        {
                                LCD_SetCursor(1,cnt_fntm1);
                                _delay_ms(2);
                                LCD_Char2LCD(0x07);


                            cnt_fntm2 = cnt_fntm1-1;
                                LCD_SetCursor(1,cnt_fntm2);
                                _delay_ms(2);
                                LCD_Msg2LCD(" ");
                                LCD_SetCursor(1,cnt_fntm2-1);
                                if(cnt_fntm2 == 1) LCD_Msg2LCD(" ");
                                if(cnt_fntm2 == 2) LCD_Msg2LCD("T ");
                                if(cnt_fntm2 == 3) LCD_Msg2LCD("I ");
                                if(cnt_fntm2 == 4) LCD_Msg2LCD("M ");
                                if(cnt_fntm2 == 5) LCD_Msg2LCD("E ");
                                if(cnt_fntm2 == 6) LCD_Msg2LCD("R ");
                                if(cnt_fntm2 == 7) LCD_Msg2LCD(": ");

                        }

                            
                    corriendo = RESET;
                    if (get_time() >= tiempo_press && cnt_pcman1 >= 15)
                    {
                        numero_g = RESET; // o mostrar el anterior poniendo, numero_g_ant
                        numero_g_ant = RESET;
                        
                        boto = BOTO_SET;
                        cnt_pcman1 = RESET;
                        cnt_fntm1 = RESET;
                        flag_espe_timer = 1;
                        tiempo_press = get_time() + MUXomg;
                    }
                }
                break;
            }

            #endif
            
            /***************************************
             *** LLAMADA DE MUESTREO
            ***************************************/
            #if PUNTO_ESTADO == CONTADOR_SEGUNDOS
                if(corriendo == CORRIENDO)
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
                }  
        //Arg: Timepo, tiempo, estado del programa, banderas
    sampling_counter(numero_g, tiempo, tiempo3, corriendo, flg_parpadeo, flag_espe_timer);

            #else PUNTO_ESTADO == DMM

                sampling_V_gra(tiempo, corriendo);

            #endif
        }

    /*****************************************************
     *** MUESTREO EN LCD
    *****************************************************/
        /***************************************
         *** CONTADOR
        ***************************************/
            #if PUNTO_ESTADO == CONTADOR_SEGUNDOS
                void sampling_counter(int16_t numero_g, uint32_t tiempo, uint32_t tiempo3, uint8_t corriendo, boolean flg_parpadeo, uint8_t flag_espe_timer)
                {
                    if (get_time() >= tiempo && corriendo != FIN)//&& (numero_g == 0 && corriendo == 1))
                    {
                        #if PUNTO_ESTADO == CONTADOR_SEGUNDOS

                            LCD_SetCursor(2,0);
                            _delay_ms(2);

                            if (corriendo != 5 && corriendo != CORRIENDO)
                                LCD_Msg2LCD("----DETENIDO----  ");

                            if(corriendo == CORRIENDO)
                            {
                                ///////------PARPADEO------{
                                if (flg_parpadeo)
                                    LCD_Msg2LCD( "   CORRIENDO    " );
                                else
                                    LCD_Msg2LCD( "###CORRIENDO### " );
                                ///////------PARPADEO------}
                            }


                        // LCD_Desp2Izq(2);   // anda desplazamiento
                        /*CONTADOR*/
                        if(flag_espe_timer == 1)
                        {   
                            char str_cnt[20];
                            memset(str_cnt,0,sizeof(str_cnt));
                            sprintf(&str_cnt[0], " TIMER: %d s     ", numero_g );

                            LCD_SetCursor(1,0);
                            _delay_ms(2);
                            LCD_Msg2LCD( &str_cnt[0] );
                        }
                        #endif

                        tiempo = get_time() + MUXomg;   
                    }
                }
                    #endif

        /***************************************
         *** DMM
        ***************************************/
            #if PUNTO_ESTADO == DMM
                void sampling_V_gra(uint32_t tiempo, uint8_t corriendo)
                {
                if (get_time() >= tiempo && corriendo != FIN)//&& (numero_g == 0 && corriendo == 1))
                    {
                    //-------LECTURA TESTER DIGITAL-------
                        uint16_t poto_sf = (uint32_t)get_AD(1) * 5000 / 1023; // mV
                        uint16_t pote = media_movil(poto_sf); // poto_sf; //
                        //-------Separar la parte entera y la decimal-------
                            uint16_t entero = pote / 1000;      // parte entera
                            uint16_t decimal = pote % 1000;     // parte decimal
                        //-------

                        //-------Crear string tipo "0.000"-------
                            char str[20];
                            memset(str, 0, sizeof(str)); 
                            /* // llena un bloque de memoria con un valor determinado.
                            //      void *memset(void *ptr, int value, size_t num);
                            //      ptr → dirección del bloque de memoria a llenar (por ejemplo, un arreglo).
                            //      value → valor que se quiere escribir (se interpreta como unsigned char, o sea de 0 a 255).
                            //      num → cantidad de bytes que se van a llenar.
                            */ 
                            sprintf(str, "DMM: %d.%03d V", entero, decimal);
                        //-------

                        //-------Mostrarlo en LCD-------
                            LCD_SetCursor(1,2);
                            _delay_ms(2);
                            LCD_Msg2LCD( &str[0] );
                        //-------
                            LCD_SetCursor(1,0);
                            _delay_ms(2);
                            LCD_Char2LCD(0x06);
                            // LCD_Msg2LCD("0");
                        //-------
                            LCD_SetCursor(1,15);
                            _delay_ms(2);
                            LCD_Char2LCD(0x05);
                            // LCD_Msg2LCD("5");
                        //-------

                    //-------BARRA PORCENTUAL-------
                        uint16_t percent = (uint32_t)(get_AD(1) * 50) / 1023;  // 0 a 100
                        percent_bar(percent);
                        tiempo = get_time() + MUXomg;   
                    }
                }
                    #endif

            /**************************
             *** BARRA DE PORCENTAJE
            **************************/
                #if BARRA == BARRA_ACTIVADA
                void percent_bar(uint16_t percent) 
                {
                    int Bars; // Number of full ||| bars to draw.
                    int Balance; //   Balance left after all |||s are drawn.
                    int i; // counting variable
            
                    Bars = percent / INX;    // cuantas barras completas (de |||) escribo?)
                    Balance = percent % INX; // se necesitan barras parciales?
                    LCD_SetCursor(2,0);

                    for (i = 0; i < Bars; i++)
                    {
                        // LCD_Msg2LCD("|");
                        // LCD_Char2LCD(0x04);
                        LCD_Char2LCD(0x02);

                    }
                    switch (Balance) {
                        case 0: 
                        LCD_Msg2LCD("                "); //     caso 0: manda un espacio que sirve para borrar el arrastre
                            break;
                        case 1: 
                        // LCD_Msg2LCD(". ");//     caso 1: escribe el caracter de una barra
                        LCD_Char2LCD(0x00);

                            break;
                        case 2: 
                        // LCD_Msg2LCD(": ");//    caso 2: escribe el caracter de 2 barras
                        LCD_Char2LCD(0x01);

                            break;
                    }
                    LCD_Msg2LCD("    ");
                }
                        #endif

/*********************************************************************************************************
 ****------MODO_PRINCIPAL-----
*********************************************************************************************************/   

//------SECUENCIA-----//
    modo_t modo = MANUAL;
    odom_t mode = MODE_DISPA_LCD;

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

        case MODE_ADQUISIDOR:
            // adquisidor_temp();

            break;
        }
        // modo_manual();

        select_ADC_ch(0);
    }
