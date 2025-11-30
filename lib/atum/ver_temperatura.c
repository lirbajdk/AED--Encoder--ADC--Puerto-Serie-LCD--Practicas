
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
        uint16_t calcular_temperatura() 
        {
            unit_t unidad_temp = get_unit_system();
            
            uint16_t adc_val = (uint32_t)get_AD(1) * 1000 / 1023;
            uint32_t temp_ = (uint32_t)adc_val * 1000 / 443;   // 443 corresponde a 44.3 -> 100.0°C
                    
            uint16_t val_prom = 0;

            switch (unidad_temp)
            {
                case CELSIUS:
                {
                    val_prom = media_movil(temp_);
                } break;
                
                case FAHRANHEIT:
                {
                    uint32_t tempF = (temp_ * 9) / 5 + 320;
                    val_prom = media_movil(tempF);
                    
                } break;
            }
            return val_prom;
        }

    /***************************************************************
     *& ***------MEDIDOR/RANGOS/TEMPERATURA-----
    ***************************************************************/ 
        void adquisidor_temp()
        {
            static uint8_t flag_GRAMBank = 0;

            if (flag_GRAMBank == 0) 
            {
                LCD_LoadCGRAMBank(1);
                LCD_SetCursor(1,0);
                LCD_Msg2LCD("                ");
                LCD_SetCursor(2,0);
                LCD_Msg2LCD("                ");
            }
            flag_GRAMBank = SET;
            static sensor_rtd_t pt100_estado = 0;

                static uint32_t tiempo = 0;
            //------//------BOTONES------//------//
                uint16_t n_button = (uint32_t)get_AD(0) * 500 / 1024;
                static uint16_t est_ant_bot = 0;
            //------//-----------RTD-----------//------//
                uint16_t pote = calcular_temperatura();//(media_movil(poto_sf) - 100) / 0.00385;// media_movil(poto_sf); // poto_sf; //
            //------//-------------------------//------//

            if (get_time() >= tiempo) 
            {
                // Evaluar estados térmicos
                if (pote <= get_memoria_temp(MEMORIA_ALAR, INFERIOR)) 
                    pt100_estado = LOWER_LEVEL_ACTIVATION;
                else if (pote >= get_memoria_temp(MEMORIA_ALAR, SUPERIOR))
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
                        if (pote < get_memoria_temp(MEMORIA_HYST, INFERIOR)) {  // Muy frío (dentro de histéresis)
                            set_bit(PORTD, CALOVENTOR);      // Resistencia para calentar
                            reset_bit(PORTD, VENTILADOR);    // Ventilador apagado
                            reset_bit(PORTC, ALARMA);
                        } else if (pote < (get_memoria_temp(MEMORIA_TEMP, ENTERO)*10 + (get_memoria_temp(MEMORIA_TEMP, DECIMAL_T)))) {  // Subiendo hacia temp_set
                            set_bit(PORTD, CALOVENTOR);      // Mantener resistencia
                            reset_bit(PORTD, VENTILADOR);    // Ventilador apagado
                            reset_bit(PORTC, ALARMA);
                        } else if (pote <= get_memoria_temp(MEMORIA_HYST, SUPERIOR)) {  // Normal (rango deseado)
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
        
                tiempo = get_time() + MUXomg;
            }
            
                ver_parametros(pote);
            
            if (n_button != APRETADO && est_ant_bot != APRETADO)
            {
                if (n_button != APRETADO && BOTON_4) 
                {
                    flg = 1;
                    flag_GRAMBank = RESET;
                }
            }est_ant_bot = n_button;
        }
        

        void ver_parametros(uint16_t pt100)
        {
                uint16_t est_ver = encoder_actualizar();
                unit_t unidad_temp = get_unit_system();

            switch (est_ver)
            {
                case VER1: case VER2: // case VER5: case VER6:
                {
                    //------ PRIMERA línea ------
                    char str1[20];
                    memset(&str1[0], 0, sizeof(str1));

                    //--- Separar temperatura en parte entera y decimal ---
                            uint16_t temp_ent = pt100/10;      // parte entera
                            uint16_t temp_dec = pt100 % 10;     // parte decimal

                    sprintf(&str1[0], " T= %1d.%1d    ", 
                            temp_ent, temp_dec);

                    LCD_SetCursor(1, 0);
                    LCD_Msg2LCD(&str1[0]);  // valor

                    LCD_SetCursor(1, 14);  
                    LCD_Char2LCD(0x02);     // °

                            if(unidad_temp == CELSIUS)
                            {
                                LCD_SetCursor(1, 12); LCD_Msg2LCD("  ");
                                LCD_SetCursor(2, 12); LCD_Msg2LCD("  ");

                                LCD_SetCursor(1, 15);  LCD_Msg2LCD("C"); // PRIMERA LINEA
                                LCD_SetCursor(2, 15);  LCD_Msg2LCD("C"); // SEGUNDA LINEA
                            }else if(unidad_temp == FAHRANHEIT)
                            {
                                LCD_SetCursor(1, 12); LCD_Msg2LCD("  ");
                                LCD_SetCursor(2, 12); LCD_Msg2LCD("  ");

                                LCD_SetCursor(1, 15);  LCD_Msg2LCD("F"); // PRIMERA LINEA
                                LCD_SetCursor(2, 15);  LCD_Msg2LCD("F"); // SEGUNDA LINEA
                            }

                    //------ SEGUNDA línea ------
                        char str1_2[20];
                        memset(str1_2, 0, sizeof(str1_2));

                    //--- Separar temperatura en parte entera y decimal ---

                        sprintf(str1_2, " Set= %d.%d   ", 
                                get_memoria_temp(MEMORIA_TEMP, ENTERO), 
                                get_memoria_temp(MEMORIA_TEMP, DECIMAL_T));
                        
                        LCD_SetCursor(2, 0);
                        LCD_Msg2LCD(str1_2);

                        LCD_SetCursor(2, 14);
                        LCD_Char2LCD(0x02);
                }break; 

                case VER3: case VER4: //case VER7: case VER8:
                {
                    //------ SEGUNDA línea ------
                    char str2[20];
                    memset(str2, 0, sizeof(str2));
                            
                    sprintf(str2, "I/S: %d.%d/%d.%d     ",    
                            get_memoria_temp(MEMORIA_HYST, INFERIOR)/10, 
                            get_memoria_temp(MEMORIA_HYST, INFERIOR)%10, 

                            get_memoria_temp(MEMORIA_HYST, SUPERIOR)/10,
                            get_memoria_temp(MEMORIA_HYST, SUPERIOR)%10);
                    
                    LCD_SetCursor(2, 0);
                    LCD_Msg2LCD(str2);
                    
                    //------ PRIMERA línea ------
                    LCD_SetCursor(1, 0);
                    LCD_Msg2LCD("lvl Hyst:   en");

                        LCD_SetCursor(1, 14);
                        LCD_Char2LCD(0x02);
                        LCD_SetCursor(1, 15);
                            SI_CELSIUS LCD_Msg2LCD("C");
                            SI_FAHRANHEIT LCD_Msg2LCD("F");

                }break; 

                case VER5: case VER6: //case VER7: case VER8:
                {
                    //------ SEGUNDA línea ------
                    char str3[20];
                    memset(str3, 0, sizeof(str3));

                    sprintf(str3, "I/S: %d.%d/%d.%d      ",    
                            get_memoria_temp(MEMORIA_ALAR, INFERIOR)/10, 
                            get_memoria_temp(MEMORIA_ALAR, INFERIOR)%10, 

                            get_memoria_temp(MEMORIA_ALAR, SUPERIOR)/10,
                            get_memoria_temp(MEMORIA_ALAR, SUPERIOR)%10);
                    
                    LCD_SetCursor(2, 0);
                    LCD_Msg2LCD(str3);

                    //------ PRIMERA línea ------
                    LCD_SetCursor(1, 0);
                    LCD_Msg2LCD("lvl Alarma: en");
                    
                        LCD_SetCursor(1, 14);
                        LCD_Char2LCD(0x02);
                        LCD_SetCursor(1, 15);
                            SI_CELSIUS LCD_Msg2LCD("C");       
                            SI_FAHRANHEIT LCD_Msg2LCD("F");        
                }break;                 
            }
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






