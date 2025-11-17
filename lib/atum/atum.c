
/*********************************************************************************************************
 ****------INCLUDES-----
*********************************************************************************************************/
    #include "timer.h"
    #include "adc.h"
    #include "atum.h"
    #include "encoder.h"
    #include "driver_lcd.h"
    #include "manjo_lcd.h"
    #include "stdio.h"
    #include "stdlib.h"
    #include "promm.h"
    #include "debouncing.h"
    #include <util/delay.h>

/*********************************************************************************************************
 ****------DEFINES-----
*********************************************************************************************************/
    #define VCC           500      // mV
    #define R_FIJA        100       // resistencia del divisor
    // #define ADC_RES       1023

    #define V_REF 5.0      // Referencia ADC
    #define ADC_RES 1023.0 // Resolución ADC


    #define CALOVENTOR    PD2
    #define VENTILADOR    PD3
    #define ALARMA        PC6

/*********************************************************************************************************
 ** ***------MENÚ_ADQUISIDOR-----
*********************************************************************************************************/
    // int8_t temperature(int8_t requested){}   
    static modos_set_t modo_seteo = ESPERA_ORDEN;

        int8_t flg_back = 0;
        
        int8_t feed_back(int8_t dato)
        {
            static uint8_t cnt = 0;
            if(cnt >= 1)
            {
                return 1;
            }else{
                return 0;
            }
            if(dato != 0)
                cnt ++;
            else{
                return 2;
                cnt = RESET;
            }
        }

    /*****************************************************************************************************
     *& ***------CONFIGURACIÓN GENERL DE LO Q VOY A SETEAR-----
    *****************************************************************************************************/
        void elegir_c_enco() // acá se selecciona la configuración (si es temperatura hysteresis etc)
        {

            // uint16_t n_button = (uint32_t)get_AD(0) * 500 / 1024;
            uint8_t enco_bot = estado_botn();
            static uint8_t enco_bot_ant = 0;

            // static uint8_t flag_modo_ant = 0;
            // static uint8_t set_ = 0;
            uint16_t cnt_modos = encoder_actualizar();

                    static uint32_t tiempo = 0;

            if (get_time() >= tiempo)//&& (numero_g == 0 && corriendo == 1))
            {
                switch (cnt_modos)
                {
                    case CNT_TEMP_1: case CNT_TEMP_2:
                    // case CNT_TEMP_3: // case CNT_TEMP_4:
                    {
                        LCD_SetCursor(1, 0);
                        _delay_us(30);
                        LCD_Msg2LCD("  SET TEMP  <--  ");

                        LCD_SetCursor(2, 0);
                        _delay_us(30);
                        LCD_Msg2LCD("  SET HYST       ");

                        // si se presiona el eje cambio al modo 
                        if (enco_bot == APRETADO && enco_bot_ant == SUELTO)
                        {
                            modo_seteo = SETEO_T_DESEADA;
                            // set_ = SETEADO;
                            LCD_SetCursor(2, 0);
                            _delay_us(30);
                            LCD_Msg2LCD("  PRESSSS ");
                            LCD_SetCursor(1, 0);
                            LCD_Msg2LCD("  PRESSSS ");
                            // seteo_temp();

                        }enco_bot_ant = enco_bot;

                    }break;

                    case CNT_HYST_1: case CNT_HYST_2:
                    // case CNT_HYST_3: // case CNT_HYST_4:
                    {
                        LCD_SetCursor(1, 0);
                        _delay_us(30);
                        LCD_Msg2LCD("  SET TEMP       ");

                        LCD_SetCursor(2, 0);
                        _delay_us(30);
                        LCD_Msg2LCD("  SET HYST  <--  ");

                        // si se presiona el eje cambio al modo 
                        if (enco_bot == APRETADO && enco_bot_ant == SUELTO)
                        {
                            modo_seteo = SETEO_HISTERESYS;
                            // set_ = SETEADO;
                        }enco_bot_ant = enco_bot;
                    }break; 

                    case CNT_ALAR_1: case CNT_ALAR_2:
                    // case CNT_ALAR_3: // case CNT_ALAR_4:
                    {
                        LCD_SetCursor(1, 0);
                        _delay_us(30);
                        LCD_Msg2LCD(" SET ALARMA <--  ");

                        LCD_SetCursor(2, 0);
                        _delay_us(30);
                        LCD_Msg2LCD("   VOLVER        ");

                        // si se presiona el eje cambio al modo 
                        if (enco_bot == APRETADO && enco_bot_ant == SUELTO)
                        {
                            modo_seteo = SETEO_ALARMAS;
                            // set_ = SETEADO;
                        }enco_bot_ant = enco_bot;

                    }break;

                    case CNT_BACK_1: case CNT_BACK_2: 
                    // case CNT_BACK_3: // case CNT_BACK_4: 
                    {
                        LCD_SetCursor(1, 0);
                        _delay_us(30);
                        LCD_Msg2LCD(" SET ALARMA      ");

                        LCD_SetCursor(2, 0);
                        _delay_us(30);
                        LCD_Msg2LCD("   VOLVER   <--  ");

                        // si se presiona el eje cambio al modo 
                        if (enco_bot == APRETADO && enco_bot_ant == SUELTO)
                        {
                            modo_seteo = ESPERA_ORDEN;
                            // hacer que vuelva a la primera funcion XD
                            flg_back = 1;
                            // set_ = RESET;
                        }enco_bot_ant = enco_bot;
                    }break;
                }
                tiempo = get_time() + MUXomg;
            }
        }


            /***************************************************
                SISTEMA DE MEMORIA (inicialmente con un default)
            ***************************************************/
                static int16_t memoria_set[3][4] =
                {                    
                    {28, 1, 0 , 0}, //~ TEMPWERATURA
                    {24, 32, 0, 0}, //~ HYSTERESIS
                    {26, 30, 0 ,0}  //~ ALARMAS
                };


        /*****************************************************************************************************
         *! ***------SETEO ESPECIFICO TEMPERATURA-----
        *****************************************************************************************************/
            /*************************************************************************************************
                ELECCIÓN DE CUANTA TEMPERATURA
            *************************************************************************************************/   
                void elegir_temp(void)
                {
                    uint8_t enco_bot = estado_botn();
                    static uint8_t enco_bot_ant = 0;
                
                    int16_t val_enco_entero =  memoria_set[MEMORIA_TEMP][ENTERO];   // parte entera
                    int16_t val_enco_decimal = memoria_set[MEMORIA_TEMP][DECIMAL_T];   // parte decimal (0-9)
                    // static float temperatura_final = 0.0;  // valor final (float)
                
                    int16_t val_enco_temp = enco_get_temp(); // tu función de incremento encoder
                    static uint8_t estado_seteo = 0; // 0 = enteros, 1 = decimales, 2 = confirmado
                    static int8_t set_1ra_vez = 0;
                            static uint32_t tiempo = 0;
                            static uint32_t tiempo_confirmacion = 0;
                            static uint8_t flg_tmpo_cnfir = 0;
                
                    if (get_time() >= tiempo) // && (numero_g == 0 && corriendo == 1))
                    {
                        //* --- Mostrar info dependiendo del estado ---
                        LCD_SetCursor(2, 0);
                        _delay_ms(1);
                        LCD_Msg2LCD("Atras: bot nro 4 ");
                    
                        char str_cnt[20];
                        memset(str_cnt, 0, sizeof(str_cnt));
                        switch (estado_seteo)
                        {
                            case ENTEROS_TEMP:      //? Modo: modificar parte entera
                            {
                                if (set_1ra_vez == SET) enco_set_temp(memoria_set[MEMORIA_TEMP][ENTERO]);
                                    
                                    val_enco_entero = val_enco_temp;
                                    set_1ra_vez = RESET;
                                sprintf(str_cnt, "Set temp: %2d.%1d C ", val_enco_entero, val_enco_decimal);
                                    memoria_set[MEMORIA_TEMP][ENTERO] = val_enco_temp;
                            }break;

                            case DECIMALES_TEMP:    //? Modo: modificar parte decimal
                            {
                                // val_enco_temp en este caso puede cambiar val_enco_decimal
                                // (podés limitarlo de 0 a 9)
                                if (val_enco_temp > 9) val_enco_temp = 9;
                                if (val_enco_temp < 0) val_enco_temp = 0;
                                val_enco_decimal = val_enco_temp;
                                sprintf(str_cnt, "Set temp: %2d.%1d C*", val_enco_entero, val_enco_decimal);
                                memoria_set[MEMORIA_TEMP][DECIMAL_T] = val_enco_decimal;
                            
                            }break;

                            case CONFIRMADOS_TEMP:  //? Modo: CONFIRMADO
                            {
                                sprintf(str_cnt, "TEMP. CONFIRMADA ");
                            }break;        
                        }
                    
                    
                        LCD_SetCursor(1, 0);
                        _delay_ms(1);
                        LCD_Msg2LCD(str_cnt);
                    
                        // --- Detectar click del encoder ---
                        if (enco_bot == APRETADO && enco_bot_ant == SUELTO)
                        {
                            if (estado_seteo == 0)      //? 1° clic → pasar a modificar decimales
                            {
                                enco_set_temp(RESET); // reseteá el contador del encoder para usarlo con decimales
                                estado_seteo = 1;
                                set_1ra_vez = SET;
                            }
                            else if (estado_seteo == 1) //? 2° clic → confirmar valor final
                            {
                                // temperatura_final = (float)val_enco_entero + ((float)val_enco_decimal / 10.0);
                                // memoria_temp[0] = temperatura_final;
                                memoria_set[MEMORIA_TEMP][ENTERO] = val_enco_entero;
                                memoria_set[MEMORIA_TEMP][DECIMAL_T] = val_enco_decimal;
                                    tiempo_confirmacion = get_time() + 1000;
                                flg_tmpo_cnfir = SET;
                                estado_seteo = 2;
                            }
                        }
                    
                        // --- Luego de confirmar ---
                        if (flg_tmpo_cnfir && get_time() > tiempo_confirmacion)
                        {
                            modo_seteo = ESPERA_ORDEN;
                            flg_tmpo_cnfir = RESET;
                            estado_seteo = RESET;
                        }
                    
                        enco_bot_ant = enco_bot;
                        tiempo = get_time() + MUXomg;
                    }
                } 


        /*****************************************************************************************************
         *! ***------SETEO ESPECIFICO ALARMAS-----
        *****************************************************************************************************/
            /*************************************************************************************************
                ELECCIÓN DE CUAL NIVEL DE ALARMA Y CUANTO
            *************************************************************************************************/
                        static int8_t lvl_alar = ALAR_SIN_DEF;
                
                void elegir_alar(int8_t alar_sup_inf)
                {
                // uint16_t n_button = (uint32_t)get_AD(0) * 500 / 1024;
                    uint8_t enco_bot = estado_botn();
                    static uint8_t enco_bot_ant = 0;
                    static int8_t cnfg_alar_ant = 0;
                    static int8_t flag_alar_selec = 0;
                    static uint8_t alar_selec_inf = 0;
                    static uint8_t alar_selec_sup = 0;
                    static int8_t signo = CERO;
                    static int8_t dato_s_i = CERO;
                    
                    uint16_t val_enco = signo * enco_get_alar() + memoria_set[MEMORIA_HYST][dato_s_i];
                
                            static uint32_t tiempo = 0;
                            static uint32_t tiempo_confirmacion = 0;
                            static int8_t flg_tmpo_cnfir = 0;
                
                    if (cnfg_alar_ant != alar_sup_inf)
                        enco_set_alar(RESET);

                
                    if (get_time() >= tiempo)//&& (numero_g == 0 && corriendo == 1))
                    {
                        switch (alar_sup_inf)
                        {
                            case ALAR_SIN_DEF:
                            {   
                                LCD_SetCursor(1,0);
                                LCD_Msg2LCD( "LVL | INF | SUP " );

                                switch (flag_alar_selec)
                                {
                                case A_SIN_SELEC:
                                    LCD_SetCursor(2,0);
                                    LCD_Msg2LCD("BOT |Nro1 |Nro2  ");
                                    break;
                                case A_I_SELEC:
                                    LCD_SetCursor(2,0);
                                    LCD_Msg2LCD("BOT | - - |");

                                        if (alar_selec_sup == SET)
                                        {
                                            LCD_SetCursor(2,10);
                                            LCD_Msg2LCD("| - - ");

                                            LCD_SetCursor(2,13);
                                            LCD_Char2LCD(0x01);                                        
                                        }
                                        
                                    LCD_SetCursor(2,7);
                                    LCD_Char2LCD(0x01);

                                    break;
                                case A_S_SELEC:
                                    LCD_SetCursor(2,10);
                                    LCD_Msg2LCD("| - - ");
            
                                        if (alar_selec_inf == SET)
                                        {
                                            LCD_SetCursor(2,0);
                                            LCD_Msg2LCD("BOT | - - |");

                                            LCD_SetCursor(2,7);
                                            LCD_Char2LCD(0x01);

                                        }
                                    LCD_SetCursor(2,13);
                                    LCD_Char2LCD(0x01);
                                    break;
                                }
                                
            
                            }break;
                        
                            case ALAR_INF:
                            {   
                                signo = SIGNO_INF;
                                dato_s_i = INFERIOR;
                                if(flg_tmpo_cnfir == 0)
                                {
                                    LCD_SetCursor(1,0);
                                    LCD_Msg2LCD( "EDIT ALARMA INF: " );
                                    
                                    char str_alar_inf[20];
                                    memset(str_alar_inf,0,sizeof(str_alar_inf));
                                        uint16_t enco_alar_ent = val_enco / 10;      // parte entera
                                        uint16_t enco_alar_dec = val_enco % 10;     // parte decimal
                                    sprintf(&str_alar_inf[0], " VALOR: %d.%d     ", enco_alar_ent, enco_alar_dec );
                                    LCD_SetCursor(2,0);
                                    _delay_ms(1);
                                    LCD_Msg2LCD( &str_alar_inf[0] );
                                }

                                // MEMORIZAR EL VALOR
                                if (enco_bot == APRETADO && enco_bot_ant == SUELTO && flg_tmpo_cnfir == 0) //si se presiona entonces se confirmó el valor
                                {
                                    tiempo_confirmacion = get_time() + 1000;
                                
                                    memoria_set[MEMORIA_ALAR][INFERIOR] = val_enco;
                                
                                    LCD_SetCursor(1,0);
                                    LCD_Msg2LCD( "INF CONFIRMADO: " );
                                                                
                                        flg_tmpo_cnfir = SET;
                                        enco_set_alar(RESET);
                                        
                                        LCD_SetCursor(2,0);
                                        LCD_Msg2LCD("BOT |     |     ");
                                        
                                }enco_bot_ant = enco_bot;
                                    if (get_time() > tiempo_confirmacion && flg_tmpo_cnfir == 1)
                                    {
                                        modo_seteo = SETEO_ALARMAS;
                                        flag_alar_selec = A_I_SELEC;
                                        flg_tmpo_cnfir = RESET;
                                            lvl_alar = RESET;
                                        alar_selec_inf = SET;
                                    }
                            }break;

                            case ALAR_SUP:
                            {   
                                signo = SIGNO_SUP;
                                dato_s_i = SUPERIOR;

                                if (flg_tmpo_cnfir == 0)
                                {
                                    
                                    LCD_SetCursor(1,0);
                                    LCD_Msg2LCD( "EDIT ALARMA SUP: " );
                                    
                                    char str_alar_sup[20];
                                    memset(str_alar_sup,0,sizeof(str_alar_sup));
                                        uint16_t enco_alar_ent = val_enco / 10;      // parte entera
                                        uint16_t enco_alar_dec = val_enco % 10;     // parte decimal
                                    sprintf(&str_alar_sup[0], " VALOR: %d.%d     ", enco_alar_ent, enco_alar_dec );
                                    LCD_SetCursor(2,0);
                                    _delay_ms(1);
                                    LCD_Msg2LCD( &str_alar_sup[0] );
                                    
                                }

                                // MEMORIZAR EL VALOR                    
                                if (enco_bot == APRETADO && enco_bot_ant == SUELTO && flg_tmpo_cnfir == 0) //si se presiona entonces se confirmó el valor
                                {
                                // val_enco = val_set_hyst_sup;
                                    tiempo_confirmacion = get_time() + 1000;
                                        memoria_set[MEMORIA_ALAR][SUPERIOR] = val_enco;                            

                                    LCD_SetCursor(1,0);
                                    LCD_Msg2LCD( "SUP CONFIRMADO: " );

                                        flg_tmpo_cnfir = SET;
                                        enco_set_alar(RESET);

                                        LCD_SetCursor(2,0);
                                        LCD_Msg2LCD("BOT |     |     ");
                                }enco_bot_ant = enco_bot;
                                    if (get_time() > tiempo_confirmacion && flg_tmpo_cnfir == 1)
                                    {
                                        modo_seteo = SETEO_ALARMAS;
                                        flag_alar_selec = A_S_SELEC;
                                        flg_tmpo_cnfir = RESET;
                                            lvl_alar = RESET;
                                        alar_selec_sup = SET;
                                    }
                            }break;
                        }
                        tiempo = get_time() + MUXomg;
                    }
                    cnfg_alar_ant = alar_sup_inf;
                }
            

        /*****************************************************************************************************
         *! ***------SETEO ESPECIFICO HYSTERESIS-----
        *****************************************************************************************************/
            /*************************************************************************************************
                ELECCIÓN DE CUAL NIVEL DE HYSTERESIS Y CUANTO
            *************************************************************************************************/
                        static int8_t lvl_hyst = HYST_SIN_DEF;

                void elegir_hyst(int8_t hyst_sup_inf)
                {
                // uint16_t n_button = (uint32_t)get_AD(0) * 500 / 1024;
                    uint8_t enco_bot = estado_botn();
                    static uint8_t enco_bot_ant = 0;
                    static int8_t cnfg_hyst_ant = 0;
                    static int8_t flag_hyst_selec = 0;
                    static uint8_t hyst_selec_inf = 0;
                    static uint8_t hyst_selec_sup = 0;
                        static int8_t signo = CERO;

                
                    uint16_t val_enco = signo * enco_get_hyst() + memoria_set[MEMORIA_TEMP][ENTERO]*10+memoria_set[MEMORIA_TEMP][DECIMAL_T];
                
                            static uint32_t tiempo = 0;
                            static uint32_t tiempo_confirmacion = 0;
                            static int8_t flg_tmpo_cnfir = 0;
                
                    if (cnfg_hyst_ant != hyst_sup_inf)
                        enco_set_hyst(RESET);

                
                    if (get_time() >= tiempo)//&& (numero_g == 0 && corriendo == 1))
                    {
                        switch (hyst_sup_inf)
                        {
                            case HYST_SIN_DEF:
                            {   
                                LCD_SetCursor(1,0);
                                LCD_Msg2LCD( "LVL | INF | SUP " );

                                switch (flag_hyst_selec)
                                {
                                case H_SIN_SELEC:
                                    LCD_SetCursor(2,0);
                                    LCD_Msg2LCD("BOT |Nro1 |Nro2  ");
                                    break;
                                case H_I_SELEC:
                                    LCD_SetCursor(2,0);
                                    LCD_Msg2LCD("BOT | - - |");

                                        if (hyst_selec_sup == SET)
                                        {
                                            LCD_SetCursor(2,10);
                                            LCD_Msg2LCD("| - - ");

                                            LCD_SetCursor(2,13);
                                            LCD_Char2LCD(0x01);                                        
                                        }
                                        
                                    LCD_SetCursor(2,7);
                                    LCD_Char2LCD(0x01);

                                    break;
                                case H_S_SELEC:
                                    LCD_SetCursor(2,10);
                                    LCD_Msg2LCD("| - - ");
            
                                        if (hyst_selec_inf == SET)
                                        {
                                            LCD_SetCursor(2,0);
                                            LCD_Msg2LCD("BOT | - - |");

                                            LCD_SetCursor(2,7);
                                            LCD_Char2LCD(0x01);

                                        }
                                    LCD_SetCursor(2,13);
                                    LCD_Char2LCD(0x01);
                                    break;
                                }
                            }break;
                        
                            case HYST_INF:
                            {   
                                signo = SIGNO_INF;                                
                                if(flg_tmpo_cnfir == 0)
                                {

                                    LCD_SetCursor(1,0);
                                    LCD_Msg2LCD( "EDIT HYST INF: " );
                                    
                                    char str_hyst_inf[20];
                                    memset(str_hyst_inf,0,sizeof(str_hyst_inf));
                                        uint16_t enco_hyst_ent = val_enco / 10;      // parte entera
                                        uint16_t enco_hyst_dec = val_enco % 10;     // parte decimal
                                    sprintf(&str_hyst_inf[0], "VALOR: %d.%d     ", enco_hyst_ent, enco_hyst_dec );
                                    LCD_SetCursor(2,0);
                                    _delay_ms(1);
                                    LCD_Msg2LCD( &str_hyst_inf[0] );
                                }

                                // MEMORIZAR EL VALOR
                                if (enco_bot == APRETADO && enco_bot_ant == SUELTO && flg_tmpo_cnfir == 0) //si se presiona entonces se confirmó el valor
                                {
                                    tiempo_confirmacion = get_time() + 1000;
                                
                                    memoria_set[MEMORIA_HYST][INFERIOR] = val_enco;
                                
                                    LCD_SetCursor(1,0);
                                    LCD_Msg2LCD( "INF CONFIRMADO: " );
                                                                
                                        flg_tmpo_cnfir = SET;
                                        enco_set_hyst(RESET);
                                        
                                        LCD_SetCursor(2,0);
                                        LCD_Msg2LCD("BOT |     |     ");
                                        
                                }enco_bot_ant = enco_bot;
                                    if (get_time() > tiempo_confirmacion && flg_tmpo_cnfir == 1)
                                    {
                                        modo_seteo = SETEO_HISTERESYS;
                                        flag_hyst_selec = H_I_SELEC;
                                        flg_tmpo_cnfir = RESET;
                                            lvl_hyst = RESET;
                                        hyst_selec_inf = SET;
                                    }
                            }break;

                            case HYST_SUP:
                            {   
                                signo = SIGNO_SUP;
                                if (flg_tmpo_cnfir == 0)
                                {
                                    
                                    LCD_SetCursor(1,0);
                                    LCD_Msg2LCD( "EDIT HYST SUP: " );
                                    
                                    char str_hyst_sup[20];
                                    memset(str_hyst_sup,0,sizeof(str_hyst_sup));
                                        uint16_t enco_hyst_ent = val_enco / 10;      // parte entera
                                        uint16_t enco_hyst_dec = val_enco % 10;     // parte decimal
                                    sprintf(&str_hyst_sup[0], "VALOR: %d.%d     ", enco_hyst_ent, enco_hyst_dec );
                                    LCD_SetCursor(2,0);
                                    _delay_ms(1);
                                    LCD_Msg2LCD( &str_hyst_sup[0] );
                                    
                                }

                                // MEMORIZAR EL VALOR                    
                                if (enco_bot == APRETADO && enco_bot_ant == SUELTO && flg_tmpo_cnfir == 0) //si se presiona entonces se confirmó el valor
                                {
                                // val_enco = val_set_hyst_sup;
                                    tiempo_confirmacion = get_time() + 1000;
                                        memoria_set[MEMORIA_HYST][SUPERIOR] = val_enco;                            

                                    LCD_SetCursor(1,0);
                                    LCD_Msg2LCD( "SUP CONFIRMADO: " );

                                        flg_tmpo_cnfir = SET;
                                        enco_set_hyst(RESET);

                                        LCD_SetCursor(2,0);
                                        LCD_Msg2LCD("BOT |     |     ");
                                }enco_bot_ant = enco_bot;
                                    if (get_time() > tiempo_confirmacion && flg_tmpo_cnfir == 1)
                                    {
                                        modo_seteo = SETEO_HISTERESYS;
                                        flag_hyst_selec = H_S_SELEC;
                                        flg_tmpo_cnfir = RESET;
                                            lvl_hyst = RESET;
                                        hyst_selec_sup = SET;
                                    }
                            }break;
                        }
                        tiempo = get_time() + MUXomg;
                    }
                    cnfg_hyst_ant = hyst_sup_inf;
                }
            

    /*****************************************************************************************************
     *& ***------FUNCION PRINCIPAL SETEO (UNIÓN DE TODAS LAS FUNCIONES)-----
    *****************************************************************************************************/ 
        void seteo_temp()   // funcion principal donde dsp de selecionarse la configuracion, ahora se configura
        {
            // static uint8_t lvl_hyst_sup = 0;
            // static uint8_t lvl_hyst_inf = 0;

            //  static int16_t cnfg_val_temp = 0;
            // static uint32_t time = 0; 
            // static uint8_t flag_time = 0;  
            /* esta variable es simplemente para avisar que pasó por segunda vez al igualarse el 
            time con el get_time, simplemente para que la primera vez q pase no me lo corra 
            de una y despues espere el tiempo definido, para q directamente al pasar ese tiempo 
            definido ahí recien empiece a desplazarse, ademas de poder indicar que el tiempo 
            trascurrido pasó y que siga desplazandose hasta llegar al caracter nulo*/

            static uint8_t idx_banc = 1;



            uint16_t n_button = (uint32_t)get_AD(0) * 500 / 1024;
            static uint16_t est_ant_bot = 0;
            // static uint16_t est_ant_bot1 = 0;
            // uint16_t pote = (uint32_t)get_AD(4) * 500 / 1024;


            switch (modo_seteo)
            {
            case ESPERA_ORDEN:
            {
                elegir_c_enco();
            } 
            break;

            case SETEO_T_DESEADA:
            {
                if (n_button != APRETADO && est_ant_bot != SUELTO)
                {
                    // if (n_button != APRETADO && BOTON_1) numer_show ++;
                    // if (n_button != APRETADO && BOTON_2) numer_show --;
                    if (n_button != APRETADO && BOTON_4) modo_seteo = ESPERA_ORDEN;
                }est_ant_bot = n_button;

                elegir_temp();

                // acá poner lo de que el primer botón sube el 2do baja y eso (caracteres personalizados banco nro 2)

            } break;

            case SETEO_HISTERESYS:
            {
                // elegir_hyst();
                    // est_ant_bot = 0;
                if (n_button != APRETADO && est_ant_bot != SUELTO)
                {
                    if      (n_button != APRETADO && BOTON_1) lvl_hyst = HYST_INF;
                    else if (n_button != APRETADO && BOTON_2) lvl_hyst = HYST_SUP;
                    else if (n_button != APRETADO && BOTON_4) 
                                modo_seteo = ESPERA_ORDEN;

                                
                }est_ant_bot = n_button;


                elegir_hyst(lvl_hyst);

            } break;
        
            case SETEO_ALARMAS:
            {
                // elegir_hyst();
                    // est_ant_bot = 0;
                if (n_button != APRETADO && est_ant_bot != SUELTO)
                {
                    if      (n_button != APRETADO && BOTON_1) lvl_alar = ALAR_INF;
                    else if (n_button != APRETADO && BOTON_2) lvl_alar = ALAR_SUP;
                    else if (n_button != APRETADO && BOTON_4) 
                                modo_seteo = ESPERA_ORDEN;
           
                }est_ant_bot = n_button;


                elegir_alar(lvl_alar);

            } break;

            case SERIE_RS232:
            {
            } 
            break;

            default:
            {
            } 
            break;
            }




                // if (n_button != APRETADO)
                // {
                // 
                //         //if (corriendo != STOP_AFTER_T_RUN)
                //         //{  
                //             if (n_button != APRETADO && BOTON_1) botot = BOTOT_1;
                //             if (n_button != APRETADO && BOTON_2) botot = BOTOT_2;
                //         //}
                // 
                //     if (n_button != APRETADO && BOTON_3) botot = BOTOT_3; //boto = BOTO_3;
                //     if (n_button != APRETADO && BOTON_4) botot = BOTOT_4;
                // 
                // }est_ant_bot = n_button;

    /*
            switch (botot) // sistema para los botones
            {
            case BOTOT_SET: // Etapa de seteo para preguntar cual boto se debe accionar
            {
             // static int8_t cnt_desp_seteo = 0 ;
                //multiplex_secuen(122223, SEC_3, pote);

                    LCD_SetCursor(2, 1);
                    LCD_Msg2LCD("P/set, pulse 1 ");
                    // LCD_Msg2LCD("Pulse el 1er botón para configurar una temperatura ");
        

                if(get_time() >= time)// || flag_time >= DESBLOQUEADO)
                {
                    LCD_Desp2Izq(1); 
                    // cnt_desp_seteo --;
                    //////////////////////////////
                        flag_time ++;
                        if(flag_time >= 2)
                            flag_time = 3;

                    //////////////////////////////
                        time = get_time() + 1000;
                }


                if (n_button != APRETADO && BOTON_1) botot = BOTOT_1;

            }
            break;

            case BOTOT_1: //-BOTÓN 1-/-BOTÓN 1-//-BOTÓN 1-//-BOTÓN 1
            {
                // *-----------------------------------------------* /

                // *-----------------------------------------------* /
                // *SI SE DESEA VOLVER O ESTRAR EN OTRA CONFIGURACIÓN    !permiso* /
                if ((n_button != 0 && BOTON_2)) botot = BOTOT_SET;
                est_ant_bot = n_button;
            }
            break;

            case BOTOT_2: //-BOTÓN 2-//-BOTÓN 2-//-BOTÓN 2-//-BOTÓN 2
            {
                // *-----------------------------------------------* /

                // *-----------------------------------------------* /
                // *SI SE DESEA VOLVER O ESTRAR EN OTRA CONFIGURACIÓN* /
                if (n_button != 0 && BOTON_2) botot = BOTOT_SET;
                est_ant_bot = n_button;
            }
            break;

            case BOTOT_3: //-BOTÓN 3-//-BOTÓN 3-//-BOTÓN 3-//-BOTÓN 3
            {
                if (n_button != 0 && BOTON_3) botot = BOTOT_SET;
                est_ant_bot = n_button;
            }
            break;

            case BOTOT_4: //-BOTÓN 4-//-BOTÓN 4-//-BOTÓN 4-//-BOTÓN 4
            {

                // *SI SE DESEA VOLVER O ESTRAR EN OTRA CONFIGURACIÓN* /
                if (n_button != 0 && BOTON_4) botot = BOTOT_SET;
            }
            break;
            }
      */      


            LCD_LoadCGRAMBank(idx_banc);
        }

    /*****************************************************************************************************
     *& ***------FUNCION PRINCIPAL MEDIDOR & ACTUADOR-----
    *****************************************************************************************************/ 
        /*****************************************************
         ****------MEDIDOR/RANGOS/TEMPERATURA-----
        *****************************************************/            


/*
        
        void adquisidor_temp() {
    static sensor_rtd_t pt100_estado = T_DESEADA_ACTIVATION;  // Inicializar en estado deseado
    static uint32_t tiempo = 0;
    
    //------//------BOTONES------//------//
    uint16_t n_button = (uint32_t)get_AD(0) * 500 / 1024;
    static uint16_t est_ant_bot = 0;
    //------//-------------------//------//
    
    //------//------Lectura ADC (PT100)------//------//
    uint16_t adc_val = get_AD(1);
    float Vout = (adc_val * VCC) / ADC_RES;  // en mV
    float Rpt100 = R_FIJA * (Vout / (VCC - Vout));  // ohms
    float temperatura = (Rpt100 - 100) / 0.385;  // °C aproximado (corrigiendo coeficiente a 0.385 para PT100 estándar)
    //------//------------------------------//------//
    
    //------//------Límites------//------//
    float temp_set = (float)memoria_set[MEMORIA_TEMP][ENTERO] + ((float)memoria_set[MEMORIA_TEMP][DECIMAL_T] / 10);
    float hyst_inf = memoria_set[MEMORIA_HYST][INFERIOR];  // margen inferior
    float hyst_sup = memoria_set[MEMORIA_HYST][SUPERIOR];  // margen superior
    float alar_inf = memoria_set[MEMORIA_ALAR][INFERIOR];  // alarma inferior
    float alar_sup = memoria_set[MEMORIA_ALAR][SUPERIOR];  // alarma superior
    float _alarma_inferior = temp_set - alar_inf;
    float _hyste_inferior = temp_set - hyst_inf;
    float _hyste_superior = temp_set + hyst_sup;
    float _alarma_superior = temp_set + alar_sup;
    //------//-------------------//------//
    
    if (get_time() >= tiempo) {
        //------evaluacion de estados termicos------//
        if (temperatura <= _alarma_inferior)
            pt100_estado = LOWER_LEVEL_ACTIVATION;
        else if (temperatura >= _alarma_superior)
            pt100_estado = UPPER_LEVEL_ACTIVATION;
        else
            pt100_estado = T_DESEADA_ACTIVATION;
        
        switch (pt100_estado) {
            case LOWER_LEVEL_ACTIVATION:  //? muy frio: activa caloventor + ventilador + alarma
                set_bit(PORTD, CALOVENTOR);
                set_bit(PORTD, VENTILADOR);
                set_bit(PORTC, ALARMA);
                break;
            
            case T_DESEADA_ACTIVATION:
                if (temperatura < _hyste_inferior) {
                    //? frio leve: caloventor + ventilador, sin alarma
                    set_bit(PORTD, CALOVENTOR);
                    set_bit(PORTD, VENTILADOR);
                    reset_bit(PORTC, ALARMA);
                } else if (temperatura >= _hyste_inferior && temperatura < temp_set) {
                    //? subiendo: mantener calefactor + ventilador
                    set_bit(PORTD, CALOVENTOR);
                    set_bit(PORTD, VENTILADOR);
                    reset_bit(PORTC, ALARMA);
                } else if (temperatura >= temp_set && temperatura <= _hyste_superior) {
                    //? normal: apaga caloventor, deja ventilador
                    reset_bit(PORTD, CALOVENTOR);
                    set_bit(PORTD, VENTILADOR);
                    reset_bit(PORTC, ALARMA);
                } else if (temperatura > _hyste_superior && temperatura < _alarma_superior) {
                    //? calor leve: apaga caloventor, mantiene ventilador (mejora: asumir ventilador para circulación/enfriado)
                    reset_bit(PORTD, CALOVENTOR);
                    set_bit(PORTD, VENTILADOR);
                    reset_bit(PORTC, ALARMA);
                }
                break;
            
            case UPPER_LEVEL_ACTIVATION:  //? Calor extremo → apaga todo y activa alarma
                reset_bit(PORTD, CALOVENTOR);
                reset_bit(PORTD, VENTILADOR);
                set_bit(PORTC, ALARMA);
                break;
        }
        
        //------ Mostrar en pantalla ------
        char str1[20];
        memset(str1, 0, sizeof(str1));
        //--- Separar temperatura en parte entera y decimal ---
        float temp_f = media_movil(temperatura);  // suavizado
        sprintf(str1, "T=%.1fC Set=%d.%dC",
                temp_f,
                memoria_set[MEMORIA_TEMP][ENTERO],
                memoria_set[MEMORIA_TEMP][DECIMAL_T]);
        LCD_SetCursor(1, 0);
        _delay_ms(1);
        LCD_Msg2LCD(str1);
        
        //------ Segunda línea ------
        char str2[20];
        memset(str2, 0, sizeof(str2));
        sprintf(str2, "H:%d/%d A:%d/%d",
                memoria_set[MEMORIA_HYST][INFERIOR],
                memoria_set[MEMORIA_HYST][SUPERIOR],
                memoria_set[MEMORIA_ALAR][INFERIOR],
                memoria_set[MEMORIA_ALAR][SUPERIOR]);
        LCD_SetCursor(2, 0);
        _delay_ms(1);
        LCD_Msg2LCD(str2);
        
        tiempo = get_time() + MUXomg;
    }
    
    if (n_button != APRETADO && est_ant_bot != APRETADO) {
        // if (n_button != APRETADO && BOTON_1) numer_show ++;
        // if (n_button != APRETADO && BOTON_2) numer_show --;
        if (n_button != APRETADO && BOTON_4) flg_back = 1;
    }
    est_ant_bot = n_button;
}
  */      
            
// Constantes para calibración
// Constantes para calibración
#define ADC_100_OHM 847  // Valor ADC para 100 Ω (0°C)
#define ADC_138_OHM 0    // Valor ADC para 138.5 Ω (100°C, ajustar tras medir)

#define ADC_MIN 0      // Valor ADC para 0°C (100 Ω)
#define ADC_MAX 1023   // Valor ADC para 100°C (138.5 Ω)
#define N_SAMPLES 8    // Número de muestras para promedio móvil

float promedio_movil(float nuevo_valor) {
    // Buffer para promedio móvil
static float adc_buffer[N_SAMPLES] = {0};
static uint8_t buffer_index = 0;
static uint8_t buffer_full = 0;
    adc_buffer[buffer_index] = nuevo_valor;
    buffer_index = (buffer_index + 1) % N_SAMPLES;
    
    if (buffer_index == 0) {
        buffer_full = 1;
    }
    
    float suma = 0.0;
    uint8_t count = buffer_full ? N_SAMPLES : buffer_index;
    
    for (uint8_t i = 0; i < count; i++) {
        suma += adc_buffer[i];
    }
    
    return suma / count;
}
            
            float calcular_temperatura(void) 
            {
                // Leer ADC
                uint16_t adc_val = get_AD(1);

                // Mapear linealmente: 100 Ω (adc_val ≈ 847) → 0°C, 138.5 Ω (adc_val ≈ 0) → 100°C
                float temperatura = ((float)((adc_val-100)/0.00385));
            
                return temperatura;

                // return adc_val;
            }

            
            void adquisidor_temp()
            {
                static sensor_rtd_t pt100_estado = 0;

                    static uint32_t tiempo = 0;

                //------//------BOTONES------//------//
                    uint16_t n_button = (uint32_t)get_AD(0) * 500 / 1024;
                    static uint16_t est_ant_bot = 0;
                //------//-------------------//------//
                //------//------POTENCIOMETRO------//------//
                    // uint16_t poto_sf = (uint32_t)get_AD(1);// * 5000 / 1023; // mV
                    // uint16_t poto_sf = (uint32_t)get_AD(1); // mV
                    float pote = calcular_temperatura();//(media_movil(poto_sf) - 100) / 0.00385;// media_movil(poto_sf); // poto_sf; //
                    // uint16_t pote = ((R_FIJA * (((p_te * VCC) / ADC_RES) / (VCC - ((p_te * VCC) / ADC_RES)))) - 100) / 0.00385;
                //------//-------------------------//------//
//pablo te amo. M

                //------//------Lectura ADC (PT100)------//------//

                    // uint16_t adc_val = get_AD(1);
                    // float Vout = (adc_val * VCC) / ADC_RES;         // en mV
                    // float Rpt100 = R_FIJA * (Vout / (VCC - Vout));  // ohms
                    // float temperatura = (Rpt100 - 100) / 0.00385; // °C aproximado
                //------//------------------------------//------//
                //------//------Límites------//------//
    float temp_set = (memoria_set[MEMORIA_TEMP][ENTERO] + (memoria_set[MEMORIA_TEMP][DECIMAL_T])/10);
    float hyst_inf = memoria_set[MEMORIA_HYST][INFERIOR];
    float hyst_sup = memoria_set[MEMORIA_HYST][SUPERIOR];
    float alar_inf = memoria_set[MEMORIA_ALAR][INFERIOR];
    float alar_sup = memoria_set[MEMORIA_ALAR][SUPERIOR];

    if (get_time() >= tiempo) {
        // Evaluar estados térmicos
        if (pote <= alar_inf) {
            pt100_estado = LOWER_LEVEL_ACTIVATION;
        } else if (pote >= alar_sup) {
            pt100_estado = UPPER_LEVEL_ACTIVATION;
        } else {
            pt100_estado = T_DESEADA_ACTIVATION;
        }

        switch (pt100_estado) {
            case LOWER_LEVEL_ACTIVATION:  // Muy frío: resistencia y ventilador encendidos, alarma activada
                set_bit(PORTD, CALOVENTOR);
                set_bit(PORTD, VENTILADOR);  // Ventilador para circulación
                set_bit(PORTC, ALARMA);
                break;

            case T_DESEADA_ACTIVATION:  // Rango normal o cercano a temp_set
                if (pote < hyst_inf) {  // Muy frío (dentro de histéresis)
                    set_bit(PORTD, CALOVENTOR);      // Resistencia para calentar
                    reset_bit(PORTD, VENTILADOR);    // Ventilador apagado
                    reset_bit(PORTC, ALARMA);
                } else if (pote < temp_set) {  // Subiendo hacia temp_set
                    set_bit(PORTD, CALOVENTOR);      // Mantener resistencia
                    reset_bit(PORTD, VENTILADOR);    // Ventilador apagado
                    reset_bit(PORTC, ALARMA);
                } else if (pote <= hyst_sup) {  // Normal (rango deseado)
                    reset_bit(PORTD, CALOVENTOR);    // Apagar resistencia
                    set_bit(PORTD, VENTILADOR);      // Ventilador para circulación
                    reset_bit(PORTC, ALARMA);
                } else {  // Calor leve (antes de alarma superior)
                    reset_bit(PORTD, CALOVENTOR);    // Apagar resistencia
                    set_bit(PORTD, VENTILADOR);      // Ventilador para enfriar
                    reset_bit(PORTC, ALARMA);
                }
                break;

            case UPPER_LEVEL_ACTIVATION:  // Calor extremo: todo apagado, alarma activada
                reset_bit(PORTD, CALOVENTOR);
                reset_bit(PORTD, VENTILADOR);
                set_bit(PORTC, ALARMA);
                break;
        }

                            uint16_t cnt_modos = encoder_actualizar();
                            static uint32_t tiempo = 0;

                    if (get_time() >= tiempo)//&& (numero_g == 0 && corriendo == 1))
                    {
                        switch (cnt_modos)
                        {
                            case CNT_TEMP_1: case CNT_TEMP_2:
                            {
                                //------ Mostrar en pantalla ------
                                char str1[20];
                                memset(&str1[0], 0, sizeof(str1));

                                //--- Separar temperatura en parte entera y decimal ---
                                // float temp_f = media_movil(temperatura);   // suavizado
                                        uint8_t temp_ent = (uint16_t)pote;      // parte entera
                                        uint8_t temp_dec = (uint16_t)pote % 10;     // parte decimal

                                //if (temp_dec > 9) temp_dec = 9; // seguridad por redondeo

                                sprintf(&str1[0], " T=%1d.%1dC       ", 
                                        temp_ent, temp_dec);
                                
                                LCD_SetCursor(1, 0);
                                LCD_Msg2LCD(&str1[0]);

                                //------ Mostrar en pantalla ------
                                    char str1_2[20];
                                    memset(str1_2, 0, sizeof(str1_2));

                                //--- Separar temperatura en parte entera y decimal ---

                                    sprintf(str1_2, " Set=%d.%dC      ", 
                                            memoria_set[MEMORIA_TEMP][ENTERO], 
                                            memoria_set[MEMORIA_TEMP][DECIMAL_T]);
                                    
                                    LCD_SetCursor(2, 0);
                                    LCD_Msg2LCD(str1_2);
                            }break;
                        
                            case CNT_HYST_1: case CNT_HYST_2:
                            {
                                //------ Segunda línea ------
                                char str2[20];
                                memset(str2, 0, sizeof(str2));
                                        
                                sprintf(str2, "HYST:%d/%d      ",    
                                        memoria_set[MEMORIA_HYST][INFERIOR], 
                                        memoria_set[MEMORIA_HYST][SUPERIOR]);
                                
                                LCD_SetCursor(1, 0);
                                LCD_Msg2LCD(str2);
                                
                                char str3[20];
                                memset(str3, 0, sizeof(str3));
                                
                                sprintf(str3, "ALARMAS:%d/%d      ",    
                                        memoria_set[MEMORIA_ALAR][INFERIOR], 
                                        memoria_set[MEMORIA_ALAR][SUPERIOR]);
                                
                                LCD_SetCursor(2, 0);
                                LCD_Msg2LCD(str3);


                            }break; 
                        
                            case CNT_ALAR_1: case CNT_ALAR_2:
                            // case CNT_ALAR_3: // case CNT_ALAR_4:
                            {

                            
                            }break;
                        
                            case CNT_BACK_1: case CNT_BACK_2: 
                            // case CNT_BACK_3: // case CNT_BACK_4: 
                            {
//                                 LCD_SetCursor(1, 0);
//                                 _delay_us(30);
//                                 LCD_Msg2LCD(" SET ALARMA      ");
//                             
//                                 LCD_SetCursor(2, 0);
//                                 _delay_us(30);
//                                 LCD_Msg2LCD("   V  ");
//                             
//                                 // si se presiona el eje cambio al modo 
//                                 if (enco_bot == APRETADO && enco_bot_ant == SUELTO)
//                                 {
//                                     modo_seteo = ESPERA_ORDEN;
//                                     // hacer que vuelva a la primera funcion XD
//                                     flg_back = 1;
//                                     // set_ = RESET;
//                                 }enco_bot_ant = enco_bot;
                            }break;
                        }
                        tiempo = get_time() + MUXomg;
                    }



                }

                if (n_button != APRETADO && est_ant_bot != APRETADO)
                {
                    // if (n_button != APRETADO && BOTON_1) numer_show ++;
                    // if (n_button != APRETADO && BOTON_2) numer_show --;
                    if (n_button != APRETADO && BOTON_4) flg_back = 1;;
                }est_ant_bot = n_button;

            }


/*
            void adquisidor_temp(void)
            {
                static sensor_rtd_t pt100_estado = 0;
                static uint32_t tiempo = 0;
            
                //------ BOTONES ------
                uint16_t n_button = (uint32_t)get_AD(0) * 500 / 1024;
                static uint16_t est_ant_bot = 0;
            
                //------ Lectura ADC (PT100) ------
                uint16_t adc_val = get_AD(1);
            
                // Evitamos usar float → todo en enteros escalados
                // Supongamos VCC = 5000 mV, ADC_RES = 1023, R_FIJA = 1000 Ω
                // temperatura (°C*10) = ((Rpt100 - 100) / 0.00385) * 10
                // Rpt100 = R_FIJA * Vout / (VCC - Vout)
                // Vout = adc_val * VCC / ADC_RES
            
                uint32_t Vout_mV = (uint32_t)adc_val * 5000 / 1023; // mV
                uint32_t Rpt100_mOhm = (1000 * Vout_mV) / (5000 - Vout_mV); // ohms
                uint32_t temp_d = ((int32_t)Rpt100_mOhm - 100) * 1000 / 385; // décimas °C (≈*10)
            
                //------ Límites ------

                uint16_t _temp_set_d = memoria_set[MEMORIA_TEMP][ENTERO] + memoria_set[MEMORIA_TEMP][DECIMAL_T];

                uint16_t _alarma_inferior_d = memoria_set[MEMORIA_TEMP][ENTERO] + memoria_set[MEMORIA_TEMP][DECIMAL_T] - memoria_set[MEMORIA_ALAR][INFERIOR];
                uint16_t _hyste_inferior_d  = memoria_set[MEMORIA_TEMP][ENTERO] + memoria_set[MEMORIA_TEMP][DECIMAL_T] - memoria_set[MEMORIA_HYST][INFERIOR];
                uint16_t _hyste_superior_d  = memoria_set[MEMORIA_TEMP][ENTERO] + memoria_set[MEMORIA_TEMP][DECIMAL_T] + memoria_set[MEMORIA_HYST][SUPERIOR];
                uint16_t _alarma_superior_d = memoria_set[MEMORIA_TEMP][ENTERO] + memoria_set[MEMORIA_TEMP][DECIMAL_T] + memoria_set[MEMORIA_ALAR][SUPERIOR];
            
                if (get_time() >= tiempo)
                {
                    //------ Evaluación de estados ------
                    if (temp_d <= _alarma_inferior_d)
                        pt100_estado = LOWER_LEVEL_ACTIVATION;
                    else if (temp_d >= _alarma_superior_d)
                        pt100_estado = UPPER_LEVEL_ACTIVATION;
                    else
                        pt100_estado = T_DESEADA_ACTIVATION;
                
                    switch (pt100_estado)
                    {
                        case LOWER_LEVEL_ACTIVATION:
                            set_bit(PORTD, CALOVENTOR);
                            set_bit(PORTD, VENTILADOR);
                            set_bit(PORTC, ALARMA);
                            break;
                    
                        case T_DESEADA_ACTIVATION:
                            if (temp_d < _hyste_inferior_d)
                            {
                                set_bit(PORTD, CALOVENTOR);
                                set_bit(PORTD, VENTILADOR);
                                reset_bit(PORTC, ALARMA);
                            }
                            else if (temp_d >= _hyste_inferior_d && temp_d < _temp_set_d)
                            {
                                set_bit(PORTD, CALOVENTOR);
                                set_bit(PORTD, VENTILADOR);
                                reset_bit(PORTC, ALARMA);
                            }
                            else if (temp_d >= _temp_set_d && temp_d <= _hyste_superior_d)
                            {
                                reset_bit(PORTD, CALOVENTOR);
                                set_bit(PORTD, VENTILADOR);
                                reset_bit(PORTC, ALARMA);
                            }
                            else if (temp_d > _hyste_superior_d && temp_d < _alarma_superior_d)
                            {
                                reset_bit(PORTD, CALOVENTOR);
                                set_bit(PORTD, VENTILADOR);
                                reset_bit(PORTC, ALARMA);
                            }
                            break;
                        
                        case UPPER_LEVEL_ACTIVATION:
                                reset_bit(PORTD, CALOVENTOR);
                                reset_bit(PORTD, VENTILADOR);
                                set_bit(PORTC, ALARMA);
                            break;
                    }
                
                    //------ Mostrar en pantalla ------
                    char str1[20];
                    char str2[20];
                    memset(str1, 0, sizeof(str1));
                    memset(str2, 0, sizeof(str2));
                
                    uint16_t temp_ent = temp_d / 10;
                    uint16_t temp_dec = abs(temp_d % 10);
                
                    sprintf(&str1[0], "T=%dC Set=%d.%dC", 
                            temp_d,// temp_ent, temp_dec, 
                            memoria_set[MEMORIA_TEMP][ENTERO],
                            memoria_set[MEMORIA_TEMP][DECIMAL_T]);
                    
                    LCD_SetCursor(1, 0);
                    _delay_ms(1);
                    LCD_Msg2LCD(&str1[0]);
                    
                    sprintf(&str2[0], "H:%d/%d   A:%d/%d", 
                            memoria_set[MEMORIA_HYST][INFERIOR],
                            memoria_set[MEMORIA_HYST][SUPERIOR],
                            memoria_set[MEMORIA_ALAR][INFERIOR],
                            memoria_set[MEMORIA_ALAR][SUPERIOR]);
                    
                    LCD_SetCursor(2, 0);
                    _delay_ms(1);
                    LCD_Msg2LCD(&str2[0]);
                    
                    tiempo = get_time() + MUXomg;
                }
            
                //------ Botones ------
                if (n_button != APRETADO && est_ant_bot != APRETADO)
                {
                    if (n_button != APRETADO && BOTON_4)
                        flg_back = 1;
                }
                est_ant_bot = n_button;
            }
*/



void mood_atum()
{
    cli();
    uint8_t current_count = get_ENCODER();
    sei();
    
        // uint16_t n_button = (uint32_t)get_AD(0) * 500 / 1024;
        uint8_t enco_bot = !estado_botn();
        // static uint8_t enco_bot_ant = 0;

        static uint16_t flag_modo = 0;
        // static uint8_t flag_modo_ant = 0;
        static uint8_t set_ = 0;

    if (set_ != SETEADO)
    {

        switch (current_count)
        {
            case CARGA:
            {
                LCD_SetCursor(2, 0);
                _delay_us(30);
                LCD_Msg2LCD("PARA EMPEZAR    ");

                LCD_SetCursor(1, 0);
                LCD_Msg2LCD("GIRE EL ENCODER ");

                flag_modo = F_SIN_ELECCION;
            }
            break;
        case MODO_MEDICION:
            {
                LCD_SetCursor(1, 0);
                _delay_us(30);
                LCD_Msg2LCD("VER MEDICION <-- ");

                LCD_SetCursor(2, 0);
                LCD_Msg2LCD("CONFIGURAR       ");

                // si se presiona el eje cambio al modo 
                if (enco_bot)
                {
                    flag_modo = F_MIDIENDO;
                    set_ = SETEADO;
                }//enco_bot_ant= enco_bot;
            }
            break;
        case MODO_CONFIGURAR:
            {
                LCD_SetCursor(1, 0);
                _delay_us(30);
                LCD_Msg2LCD("VER MEDICION     ");

                LCD_SetCursor(2, 0);
                LCD_Msg2LCD("CONFIGURAR   <-- ");

                if (enco_bot)
                {
                    flag_modo = F_CONFIGURANDO;
                    set_ = SETEADO;
                }
            }
            break; 
        }
    }

    switch (flag_modo)
    {
    case F_MIDIENDO:        adquisidor_temp();
        break;
    case F_CONFIGURANDO:    seteo_temp();
        break;
    default:
        break;
    }

    if(flg_back == 1)
    {
        set_ = RESET;
        flag_modo = RESET;
        flg_back = RESET;
    }

    // seteo_temp();
    // adquisidor_temp();
        //encoder_actualizar();
        
        select_ADC_ch(0);
}