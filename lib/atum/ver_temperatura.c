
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
 *& ***------FUNCION PRINCIPAL MEDIDOR & ACTUADOR-----
 *****************************************************************************************************/ 
        uint8_t flg = 0;
    /***************************************************************
     *& ***------MEDIDOR/RANGOS/TEMPERATURA-----
    ***************************************************************/                     
        // Constantes para calibración
        // Constantes para calibración
        #define ADC_100_OHM 847  // Valor ADC para 100 Ω (0°C)
        #define ADC_138_OHM 0    // Valor ADC para 138.5 Ω (100°C, ajustar tras medir)

        #define ADC_MIN 0      // Valor ADC para 0°C (100 Ω)ienjshfgiushgpojds
        #define ADC_MAX 1023   // Valor ADC para 100°C (138.5 Ω)

        #define ADC_RES 1023.0f
        #define VCC 5.0f
        #define R_FIXED 1000.0f   // <-- poné el valor real de tu R fija en ohms

    /***************************************************************
     *& ***------MEDIR-----
    ***************************************************************/ 
        float calcular_temperatura() 
        {
            uint16_t adc_val = get_AD(1); // lectura 0..1023
            float Vadc = (adc_val * VCC) / ADC_RES; // V
            // Evitar división por cero
            if (Vadc <= 0.0001f) return -1000.0f;
            if (Vadc >= VCC - 0.0001f) return 1000.0f;
            // Rpt = R_fixed * (Vadc / (Vcc - Vadc))
            float Rpt = R_FIXED * (Vadc / (VCC - Vadc));
            // temperatura lineal aproximada
            float temp = (Rpt - 100.0f) / 0.00385f;
            return temp;
        }

    /***************************************************************
     *& ***------MEDIDOR/RANGOS/TEMPERATURA-----
    ***************************************************************/ 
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
            float temp_set = (get_memoria_temp(MEMORIA_TEMP, ENTERO) + (get_memoria_temp(MEMORIA_TEMP, DECIMAL_T))/10);
            float hyst_inf = get_memoria_temp(MEMORIA_HYST, INFERIOR)/10;
            float hyst_sup = get_memoria_temp(MEMORIA_HYST, SUPERIOR)/10;
            float alar_inf = get_memoria_temp(MEMORIA_ALAR, INFERIOR)/10;
            float alar_sup = get_memoria_temp(MEMORIA_ALAR, SUPERIOR)/10;

            if (get_time() >= tiempo) {
                // Evaluar estados térmicos
                if (pote <= alar_inf) 
                    pt100_estado = LOWER_LEVEL_ACTIVATION;
                else if (pote >= alar_sup)
                    pt100_estado = UPPER_LEVEL_ACTIVATION;
                else 
                    pt100_estado = T_DESEADA_ACTIVATION;
            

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
        
                        uint16_t est_ver = encoder_actualizar();
                        static uint32_t tiempo = 0;

                if (get_time() >= tiempo)//&& (numero_g == 0 && corriendo == 1))
                {
                    switch (est_ver)
                    {
                        case VER1: case VER2:
                        {
                            //------ Mostrar en pantalla ------
                            char str1[20];
                            memset(&str1[0], 0, sizeof(str1));

                            //--- Separar temperatura en parte entera y decimal ---
                            // float temp_f = media_movil(temperatura);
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
                                        get_memoria_temp(MEMORIA_TEMP, ENTERO), 

                                        get_memoria_temp(MEMORIA_TEMP, DECIMAL_T));
                                
                                LCD_SetCursor(2, 0);
                                LCD_Msg2LCD(str1_2);
                        }break;
                    
                        case VER3: case VER4:
                        {
                            //------ Segunda línea ------
                            char str2[20];
                            memset(str2, 0, sizeof(str2));
                                    
                            sprintf(str2, "HYST: %d.%d/%d.%d      ",    
                                    get_memoria_temp(MEMORIA_HYST, INFERIOR)/10, 
                                    get_memoria_temp(MEMORIA_HYST, INFERIOR)%10, 

                                    get_memoria_temp(MEMORIA_HYST, SUPERIOR)/10,
                                    get_memoria_temp(MEMORIA_HYST, SUPERIOR)%10);
                            
                            LCD_SetCursor(1, 0);
                            LCD_Msg2LCD(str2);
                            
                            char str3[20];
                            memset(str3, 0, sizeof(str3));
                            
                            sprintf(str3, "ALAR:%d.%d/%d.%d      ",    
                                    get_memoria_temp(MEMORIA_ALAR, INFERIOR)/10, 
                                    get_memoria_temp(MEMORIA_ALAR, INFERIOR)%10, 

                                    get_memoria_temp(MEMORIA_ALAR, SUPERIOR)/10,
                                    get_memoria_temp(MEMORIA_ALAR, SUPERIOR)%10);
                            
                            LCD_SetCursor(2, 0);
                            LCD_Msg2LCD(str3);


                        }break; 
                    
                        case VER5: case VER6:
                        // case CNT_ALAR_3: // case CNT_ALAR_4:
                        {

                        
                        }break;
                    
                        case VER7: case VER8: 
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
                if (n_button != APRETADO && BOTON_4) flg = 1;
            }est_ant_bot = n_button;

        }

    /***************************************************************
     *& ***------SETTER Y GETTER TEMPERATURA-----
    ***************************************************************/ 

        uint8_t funcion_flg_back()
        {
            return flg;
        }
        
        void funcion_flg_reset(uint8_t set)
        {
            flg = set;
        }






