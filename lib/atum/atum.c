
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
    #include "ver_temperatura.h"
    #include "memoria_temperatura.h"
    #include "configurar_temperatura.h"

/*********************************************************************************************************
 ****------DEFINES-----
*********************************************************************************************************/
    #define VCC           500      // mV
    #define R_FIJA        100       // resistencia del divisor
    // #define ADC_RES       1023

    #define V_REF 5.0      // Referencia ADC
    #define ADC_RES 1023.0 // Resolución ADC




/*********************************************************************************************************
 ** ***------MENÚ_ADQUISIDOR-----
*********************************************************************************************************/
    // int8_t temperature(int8_t requested){}   
    // modos_set_t modo_seteo = ESPERA_ORDEN;

        uint8_t flg_back = 0;

/*****************************************************************************************************
 *~ ***------CONFIGURACIÓN GENERL DE LO Q VOY A SETEAR-----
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
                        //// modo_seteo = SETEO_T_DESEADA;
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
                        //// modo_seteo = SETEO_HISTERESYS;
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
                        //// modo_seteo = SETEO_ALARMAS;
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
                        //// modo_seteo = ESPERA_ORDEN;
                        // hacer que vuelva a la primera funcion XD
                        flg_back = 1;
                        // set_ = RESET;
                    }enco_bot_ant = enco_bot;
                }break;
            }
            tiempo = get_time() + MUXomg;
        }
    }

/*****************************************************************************************************
 *~ ***------INICIO DEL PROGRAMA-----
*****************************************************************************************************/ 
    void mood_atum()
    {
        cli();
        uint8_t current_count = get_ENCODER();
        sei();
        
        flg_back = funcion_flg_back();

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
            funcion_flg_reset(RESET);

        }
            select_ADC_ch(0);
    }


