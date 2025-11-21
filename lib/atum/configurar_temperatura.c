
/*********************************************************************************************************
 ****------INCLUDES-----
*********************************************************************************************************/
    #include "ver_temperatura.h"
    #include "memoria_temperatura.h"
    #include "configurar_temperatura.h"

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
    #include "promm.h"

/*********************************************************************************************************
 ****------DEFINES-----
*********************************************************************************************************/
    #define CALOVENTOR    PD2
    #define VENTILADOR    PD3
    #define ALARMA        PC6


    /*****************************************************************************************************
     *! ***------SETEO ESPECIFICO TEMPERATURA-----
    *****************************************************************************************************/
        modos_set_t modo_seteo = ESPERA_ORDEN;
        /*************************************************************************************************
            ELECCIÓN DE CUANTA TEMPERATURA
        *************************************************************************************************/   
            void elegir_temp(void)
            {

                int8_t enco_bot = estado_botn();
                
                static uint8_t enco_bot_ant = 0;
            
                int16_t val_enco_entero =  get_memoria_temp(MEMORIA_TEMP, ENTERO);   // parte entera
                int16_t val_enco_decimal = get_memoria_temp(MEMORIA_TEMP, DECIMAL_T);   // parte decimal (0-9)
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
                            if (set_1ra_vez == SET) enco_set_temp(get_memoria_temp(MEMORIA_TEMP, ENTERO));
                                
                                val_enco_entero = val_enco_temp;
                                set_1ra_vez = RESET;
                            sprintf(str_cnt, "Set temp: %2d.%1d C ", val_enco_entero, val_enco_decimal);
                                set_memoria_temp(MEMORIA_TEMP, ENTERO, val_enco_temp);
                        }break;

                        case DECIMALES_TEMP:    //? Modo: modificar parte decimal
                        {
                            // val_enco_temp en este caso puede cambiar val_enco_decimal
                            // (podés limitarlo de 0 a 9)
                            if (val_enco_temp > 9) val_enco_temp = 9;
                            if (val_enco_temp < 0) val_enco_temp = 0;
                            val_enco_decimal = val_enco_temp;
                            sprintf(str_cnt, "Set temp: %2d.%1d C*", val_enco_entero, val_enco_decimal);
                                set_memoria_temp(MEMORIA_TEMP, DECIMAL_T, val_enco_decimal);
                        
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
                            set_memoria_temp(MEMORIA_TEMP, ENTERO, val_enco_entero);
                            set_memoria_temp(MEMORIA_TEMP, DECIMAL_T, val_enco_decimal);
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
                
                uint16_t val_enco = signo * enco_get_alar() + get_memoria_temp(MEMORIA_HYST, dato_s_i);
            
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
                            
                                set_memoria_temp(MEMORIA_ALAR, INFERIOR, val_enco);
                            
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
                                    set_memoria_temp(MEMORIA_ALAR, SUPERIOR, val_enco);                            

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

            
                uint16_t val_enco = signo * enco_get_hyst() + get_memoria_temp(MEMORIA_TEMP, ENTERO)*10+get_memoria_temp(MEMORIA_TEMP, DECIMAL_T);
            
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
                            
                                set_memoria_temp(MEMORIA_HYST, INFERIOR, val_enco);
                            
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
                                    set_memoria_temp(MEMORIA_HYST, SUPERIOR, val_enco);                            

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
 *! ***------FUNCION PRINCIPAL SETEO (UNIÓN DE TODAS LAS FUNCIONES)-----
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

        // static uint8_t idx_banc = 1;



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
        }

    }
    
//        uint8_t funcion_flg_back()
//        {
//            return flg;
//        }
//        
//        uint8_t funcion_flg_reset(uint8_t set)
//        {
//            flg = set;
//        }





