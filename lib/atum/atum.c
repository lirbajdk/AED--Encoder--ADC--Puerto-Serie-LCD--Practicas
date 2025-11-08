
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
    #include "debouncing.h"
    #include <util/delay.h>

/*********************************************************************************************************
 ****------MENÚ_ADQUISIDOR-----
*********************************************************************************************************/
    // int8_t temperature(int8_t requested){}   
    static modos_set_t modo_seteo = ESPERA_ORDEN;

    void elegir_c_enco()
    {
            cli();
            uint8_t current_count = get_ENCODER();
            sei();
    
        // uint16_t n_button = (uint32_t)get_AD(0) * 500 / 1024;
        uint8_t enco_bot = estado_botn();
        static uint8_t enco_bot_ant = 0;

        static uint16_t flag_modo = 0;
        // static uint8_t flag_modo_ant = 0;
        static uint8_t set_ = 0;
        static uint8_t cnt_modos = 0;
        static uint8_t cnt_modos_copy = 0;

                static uint32_t tiempo = 0;

    if (get_time() >= tiempo && flag_modo == 0)//&& (numero_g == 0 && corriendo == 1))
    {

                // ---- CONTROL DE GIRO ----
    if (current_count == GIRO_DER)
    {
        if (cnt_modos < CNT_BACK)
            cnt_modos++;
        
        current_count = 2;
        
    }
    else if (current_count == GIRO_IZQ)
    {
        if (cnt_modos > CNT_TEMP)
            cnt_modos--;
            
        current_count = 2;

    }
    
           // cnt_modos += cnt_modos_copy;
           flag_modo = 1;
        }
        tiempo = get_time() + MUXomg;
            
        if (set_ != SETEADO)
        {
            switch (cnt_modos)
            {
                case CNT_TEMP:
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
                        set_ = SETEADO;
                    }enco_bot_ant = enco_bot;

                }break;

                case CNT_HYST:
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
                        set_ = SETEADO;
                    }enco_bot_ant = enco_bot;
                }break; 


                case CNT_ALAR:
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
                        set_ = SETEADO;
                    }enco_bot_ant = enco_bot;

                }break;
                
                case CNT_BACK: 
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
                        modo_seteo = SETEO_ALARMAS;
                        set_ = SETEADO;
                    }enco_bot_ant = enco_bot;
                }break;
            }
            modo_seteo = ESPERA_ORDEN;
        }
        if(cnt_modos)
        {

        }
    }

    void seteo_temp()
    {

        static int16_t cnfg_val_temp = 0;

        static uint32_t time = 0; 
        static uint8_t flag_time = 0;  
        /* esta variable es simplemente para avisar que pasó por segunda vez al igualarse el 
        time con el get_time, simplemente para que la primera vez q pase no me lo corra 
        de una y despues espere el tiempo definido, para q directamente al pasar ese tiempo 
        definido ahí recien empiece a desplazarse, ademas de poder indicar que el tiempo 
        trascurrido pasó y que siga desplazandose hasta llegar al caracter nulo*/

        static uint8_t idx_banc = 1;

        static uint8_t leer_seteos = 0;
        
        static bototemp_t botot = BOTOT_SET;

        uint16_t n_button = (uint32_t)get_AD(0) * 500 / 1024;
        static uint16_t est_ant_bot = 0;
        // static uint16_t est_ant_bot1 = 0;
        // uint16_t pote = (uint32_t)get_AD(4) * 500 / 1024;


        switch (modo_seteo)
        {
        case ESPERA_ORDEN:
        {
            elegir_c_enco();

            /*
            if (n_button != APRETADO && est_ant_bot != APRETADO)
            {
                if (n_button != APRETADO && BOTON_1) modo_seteo = SETEO_T_DESEADA;
                if (n_button != APRETADO && BOTON_2) modo_seteo = SETEO_HISTERESYS;
        
                if (n_button != APRETADO && BOTON_3) modo_seteo = SETEO_ALARMAS; //boto = BOTO_3;
                if (n_button != APRETADO && BOTON_4) modo_seteo = MIDIENDO;
            
            }est_ant_bot = n_button;
            */

        } 
        break;

        case SETEO_T_DESEADA:
        {
            desired_temperature(cnfg_val_temp);
            
            char str_cnt[20];
            memset(str_cnt,0,sizeof(str_cnt));
            sprintf(&str_cnt[0], "Set temp: %d°  ", cnfg_val_temp );
            LCD_SetCursor(1,0);
            _delay_ms(1);
            LCD_Msg2LCD( &str_cnt[0] );

            // acá poner lo de que el primer botón sube el 2do baja y eso (caracteres personalizados banco nro 2)


        } 
        break;
        
        case SETEO_HISTERESYS:
        {
        } 
        break;
    
        case SETEO_ALARMAS:
            
        
            break;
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

    void desired_temperature(uint16_t numero_set)
    {
        static bototemp_t botot = BOTOT_SET;
        uint16_t n_button = (uint32_t)get_AD(0) * 500 / 1024;
        static uint16_t est_ant_bot = 0;

        switch (botot) // sistema para los botones
        {
        case BOTOT_SET: // Etapa de seteo para preguntar cual boto se debe accionar
        {
         // static int8_t cnt_desp_seteo = 0 ;
            //multiplex_secuen(122223, SEC_3, pote);

                LCD_SetCursor(2, 1);
                LCD_Msg2LCD("P/set, pulse 1 ");
                // LCD_Msg2LCD("Pulse el 1er botón para configurar una temperatura ");
 

            if (n_button != APRETADO && est_ant_bot != APRETADO)
            {
                if (n_button != APRETADO && BOTON_1) botot = BOTO_1;
                if (n_button != APRETADO && BOTON_2) botot = BOTO_2;

                if (n_button != APRETADO && BOTON_3) botot = BOTO_3; //boto = BOTO_3;
                if (n_button != APRETADO && BOTON_4) botot = BOTO_4;
            
            }est_ant_bot = n_button;


            if (n_button != APRETADO && BOTON_1) botot = BOTOT_1;

        }
        break;

        case BOTOT_1: //-BOTÓN 1-/-BOTÓN 1-//-BOTÓN 1-//-BOTÓN 1
        {
            // *-----------------------------------------------* /
                numero_set ++;
                if (numero_set >= 850)
                    numero_set = 850;
                
            // *-----------------------------------------------* /
            // if ((n_button != 0 && BOTON_2)) 
            botot = BOTOT_SET;
            // est_ant_bot = n_button;
        }
        break;

        case BOTOT_2: //-BOTÓN 2-//-BOTÓN 2-//-BOTÓN 2-//-BOTÓN 2
        {
            // *-----------------------------------------------* /
                numero_set --;
                if (numero_set <= -200)
                    numero_set = -200;

            // *-----------------------------------------------* /
            // if ((n_button != 0 && BOTON_2)) 
            botot = BOTOT_SET;
            // est_ant_bot = n_button;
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

        return numero_set;
    }



    /*****************************************************
     ****------MEDIDOR/RANGOS/TEMPERATURA-----
    *****************************************************/
        void adquisidor_temp()
        {
            static sensor_rtd_t pt100_estado = 0;

            static int8_t set_temp = 0;
                // static uint8_t corriendo = 0;
                static uint32_t tiempo = 0;
                // static boolean flg_parpadeo = 0;

                //------//------BOTONES------//------//
                // uint16_t n_button = (uint32_t)get_AD(0) * 500 / 1024;
                //------//-------------------//------//
                //------//------SENSOR_RTD------//------//
                uint16_t sensor_pt100 = (uint32_t)get_AD(1) * 5000 / 1023; // ES LA MEDICIÓN DEL AMBIENTE EN TIEMPO REAL
                //------//---------------------//------//
                //------//------POTENCIOMETRO------//------//
                // uint16_t poto_sf = (uint32_t)get_AD(2) * 5000 / 1023; // mV
                // uint16_t pote = media_movil(poto_sf); // poto_sf; //
                //------//-------------------------//------//

            if (get_time() >= tiempo)//&& (numero_g == 0 && corriendo == 1))
            {
                    /*LCD_SetCursor(2,0);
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
                    }*/
                
                    if (sensor_pt100 > UPPER_LEVEL) pt100_estado = UPPER_LEVEL_ACTIVATION;      // si supera el limite
                                        else        pt100_estado = T_DESEADA_ACTIVATION;        // sino sigue dentro del rango (no hacer nada)
                    if (sensor_pt100 < LOWER_LEVEL) pt100_estado = LOWER_LEVEL_ACTIVATION;      // si baja del limite
                                        else        pt100_estado = T_DESEADA_ACTIVATION;        // sino sigue dentro del rango (no hacer nada)
                
                switch (pt100_estado)
                {
                    case UPPER_LEVEL_ACTIVATION:
                    {
                        /*APAGAR TODO*/

                    }  break;

                    case T_DESEADA_ACTIVATION:
                    {
                        /*APAGAR CALOVENTOR*/
                        /*DEJAR ENCENDIDO VENTILADOR*/

                    }  break;

                    case LOWER_LEVEL_ACTIVATION:
                    {


                    }  break;

                }

                if (sensor_pt100 >= UPPER_LEVEL)
                {
                    
                
                }
                if (sensor_pt100 <= LOWER_LEVEL)
                {
                    /* code */
                }
                

                
                // char str_cnt[20];
                // memset(str_cnt,0,sizeof(str_cnt));
                // sprintf(&str_cnt[0], " TIMER: %d s     ", numero_g );
                // LCD_SetCursor(1,0);
                // _delay_ms(2);
                // LCD_Msg2LCD( &str_cnt[0] );
                
                tiempo = get_time() + MUXomg;   
            }




        }




void mood_atum()
{
    cli();
    uint8_t current_count = get_ENCODER();
    sei();
    
        // uint16_t n_button = (uint32_t)get_AD(0) * 500 / 1024;
        uint8_t enco_bot = !estado_botn();

        static uint16_t flag_modo = 2;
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
                LCD_Msg2LCD("PARA EMPEZAR ");

                LCD_SetCursor(1, 0);
                LCD_Msg2LCD("GIRE EL ENCODER ");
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
                }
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
    case F_MIDIENDO: 
        break;
    case F_CONFIGURANDO:   seteo_temp();
        break;
    //case F_SIN_ELECCION:     // 

    //    break;
    default:
        break;
    }


    // seteo_temp();
//     adquisidor_temp();
        //encoder_actualizar();
        
        select_ADC_ch(0);
}