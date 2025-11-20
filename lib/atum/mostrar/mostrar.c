
/*********************************************************************************************************
 ****------INCLUDES-----
*********************************************************************************************************/
    #include "timer.h"
    #include "mostrar.h"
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
//     #define VCC           500      // mV
//     #define R_FIJA        100       // resistencia del divisor
//     // #define ADC_RES       1023

//     #define V_REF 5.0      // Referencia ADC
//     #define ADC_RES 1023.0 // Resolución ADC


//     #define CALOVENTOR    PD2
//     #define VENTILADOR    PD3
//     #define ALARMA        PC6

// /*****************************************************************************************************
//  *! ***------ -----
// *****************************************************************************************************/
//         uint8_t flg_back;
//     /*****************************************************************************************************
//      *& ***------FUNCION PRINCIPAL MEDIDOR & ACTUADOR-----
//     *****************************************************************************************************/ 
//         /*****************************************************
//          ****------MEDIDOR/RANGOS/TEMPERATURA-----
//         *****************************************************/                     
//     // Constantes para calibración
//     // Constantes para calibración
//     #define ADC_100_OHM 847  // Valor ADC para 100 Ω (0°C)
//     #define ADC_138_OHM 0    // Valor ADC para 138.5 Ω (100°C, ajustar tras medir)

//     #define ADC_MIN 0      // Valor ADC para 0°C (100 Ω)ienjshfgiushgpojds
//     #define ADC_MAX 1023   // Valor ADC para 100°C (138.5 Ω)
//     #define N_SAMPLES 8    // Número de muestras para promedio móvil

//         float promedio_movil(float nuevo_valor) 
//         {
//             // Buffer para promedio móvil
//             static float adc_buffer[N_SAMPLES] = {0};
//             static uint8_t buffer_index = 0;
//             static uint8_t buffer_full = 0;
//             adc_buffer[buffer_index] = nuevo_valor;
//             buffer_index = (buffer_index + 1) % N_SAMPLES;
    
//             if (buffer_index == 0) {
//                 buffer_full = 1;
//             }

//             float suma = 0.0;
//             uint8_t count = buffer_full ? N_SAMPLES : buffer_index;
    
//             for (uint8_t i = 0; i < count; i++) {
//                 suma += adc_buffer[i];
//             }
    
//             return suma / count;    
//         }
            
//             float calcular_temperatura(void) 
//             {
//                 // Leer ADC
//                 uint16_t adc_val = get_AD(1);

//                 // Mapear linealmente: 100 Ω (adc_val ≈ 847) → 0°C, 138.5 Ω (adc_val ≈ 0) → 100°C

//                 float temperatura = ((float)((adc_val-100)/0.00385));
            
//                 return temperatura;

//                 // return adc_val;
//             }

            
//             void adquisidor_temp()
//             {
//                 static sensor_rtd_t pt100_estado = 0;

//                     static uint32_t tiempo = 0;

//                 //------//------BOTONES------//------//
//                     uint16_t n_button = (uint32_t)get_AD(0) * 500 / 1024;
//                     static uint16_t est_ant_bot = 0;
//                 //------//-------------------//------//
//                 //------//------POTENCIOMETRO------//------//
//                     // uint16_t poto_sf = (uint32_t)get_AD(1);// * 5000 / 1023; // mV
//                     // uint16_t poto_sf = (uint32_t)get_AD(1); // mV
//                     float pote = calcular_temperatura();//(media_movil(poto_sf) - 100) / 0.00385;// media_movil(poto_sf); // poto_sf; //
//                     // uint16_t pote = ((R_FIJA * (((p_te * VCC) / ADC_RES) / (VCC - ((p_te * VCC) / ADC_RES)))) - 100) / 0.00385;
//                 //------//-------------------------//------//
// //pablo te amo. M

//                 //------//------Lectura ADC (PT100)------//------//

//                     // uint16_t adc_val = get_AD(1);
//                     // float Vout = (adc_val * VCC) / ADC_RES;         // en mV
//                     // float Rpt100 = R_FIJA * (Vout / (VCC - Vout));  // ohms
//                     // float temperatura = (Rpt100 - 100) / 0.00385; // °C aproximado
//                 //------//------------------------------//------//
//                 //------//------Límites------//------//
//     float temp_set = (memoria_set[MEMORIA_TEMP][ENTERO] + (memoria_set[MEMORIA_TEMP][DECIMAL_T])/10);
//     float hyst_inf = memoria_set[MEMORIA_HYST][INFERIOR];
//     float hyst_sup = memoria_set[MEMORIA_HYST][SUPERIOR];
//     float alar_inf = memoria_set[MEMORIA_ALAR][INFERIOR];
//     float alar_sup = memoria_set[MEMORIA_ALAR][SUPERIOR];

//     if (get_time() >= tiempo) {
//         // Evaluar estados térmicos
//         if (pote <= alar_inf) {
//             pt100_estado = LOWER_LEVEL_ACTIVATION;
//         } else if (pote >= alar_sup) {
//             pt100_estado = UPPER_LEVEL_ACTIVATION;
//         } else {
//             pt100_estado = T_DESEADA_ACTIVATION;
//         }

//         switch (pt100_estado) {
//             case LOWER_LEVEL_ACTIVATION:  // Muy frío: resistencia y ventilador encendidos, alarma activada
//                 set_bit(PORTD, CALOVENTOR);
//                 set_bit(PORTD, VENTILADOR);  // Ventilador para circulación
//                 set_bit(PORTC, ALARMA);
//                 break;

//             case T_DESEADA_ACTIVATION:  // Rango normal o cercano a temp_set
//                 if (pote < hyst_inf) {  // Muy frío (dentro de histéresis)
//                     set_bit(PORTD, CALOVENTOR);      // Resistencia para calentar
//                     reset_bit(PORTD, VENTILADOR);    // Ventilador apagado
//                     reset_bit(PORTC, ALARMA);
//                 } else if (pote < temp_set) {  // Subiendo hacia temp_set
//                     set_bit(PORTD, CALOVENTOR);      // Mantener resistencia
//                     reset_bit(PORTD, VENTILADOR);    // Ventilador apagado
//                     reset_bit(PORTC, ALARMA);
//                 } else if (pote <= hyst_sup) {  // Normal (rango deseado)
//                     reset_bit(PORTD, CALOVENTOR);    // Apagar resistencia
//                     set_bit(PORTD, VENTILADOR);      // Ventilador para circulación
//                     reset_bit(PORTC, ALARMA);
//                 } else {  // Calor leve (antes de alarma superior)
//                     reset_bit(PORTD, CALOVENTOR);    // Apagar resistencia
//                     set_bit(PORTD, VENTILADOR);      // Ventilador para enfriar
//                     reset_bit(PORTC, ALARMA);
//                 }
//                 break;

//             case UPPER_LEVEL_ACTIVATION:  // Calor extremo: todo apagado, alarma activada
//                 reset_bit(PORTD, CALOVENTOR);
//                 reset_bit(PORTD, VENTILADOR);
//                 set_bit(PORTC, ALARMA);
//                 break;
//         }

//                             uint16_t cnt_modos = encoder_actualizar();
//                             static uint32_t tiempo = 0;

//                     if (get_time() >= tiempo)//&& (numero_g == 0 && corriendo == 1))
//                     {
//                         switch (cnt_modos)
//                         {
//                             case CNT_TEMP_1: case CNT_TEMP_2:
//                             {
//                                 //------ Mostrar en pantalla ------
//                                 char str1[20];
//                                 memset(&str1[0], 0, sizeof(str1));

//                                 //--- Separar temperatura en parte entera y decimal ---
//                                 // float temp_f = media_movil(temperatura);   // suavizado
//                                         uint8_t temp_ent = (uint16_t)pote;      // parte entera
//                                         uint8_t temp_dec = (uint16_t)pote % 10;     // parte decimal

//                                 //if (temp_dec > 9) temp_dec = 9; // seguridad por redondeo

//                                 sprintf(&str1[0], " T=%1d.%1dC       ", 
//                                         temp_ent, temp_dec);
                                
//                                 LCD_SetCursor(1, 0);
//                                 LCD_Msg2LCD(&str1[0]);

//                                 //------ Mostrar en pantalla ------
//                                     char str1_2[20];
//                                     memset(str1_2, 0, sizeof(str1_2));

//                                 //--- Separar temperatura en parte entera y decimal ---

//                                     sprintf(str1_2, " Set=%d.%dC      ", 
//                                             memoria_set[MEMORIA_TEMP][ENTERO], 
//                                             memoria_set[MEMORIA_TEMP][DECIMAL_T]);
                                    
//                                     LCD_SetCursor(2, 0);
//                                     LCD_Msg2LCD(str1_2);
//                             }break;
                        
//                             case CNT_HYST_1: case CNT_HYST_2:
//                             {
//                                 //------ Segunda línea ------
//                                 char str2[20];
//                                 memset(str2, 0, sizeof(str2));
                                        
//                                 sprintf(str2, "HYST:%d/%d      ",    
//                                         memoria_set[MEMORIA_HYST][INFERIOR], 
//                                         memoria_set[MEMORIA_HYST][SUPERIOR]);
                                
//                                 LCD_SetCursor(1, 0);
//                                 LCD_Msg2LCD(str2);
                                
//                                 char str3[20];
//                                 memset(str3, 0, sizeof(str3));
                                
//                                 sprintf(str3, "ALARMAS:%d/%d      ",    
//                                         memoria_set[MEMORIA_ALAR][INFERIOR], 
//                                         memoria_set[MEMORIA_ALAR][SUPERIOR]);
                                
//                                 LCD_SetCursor(2, 0);
//                                 LCD_Msg2LCD(str3);


//                             }break; 
                        
//                             case CNT_ALAR_1: case CNT_ALAR_2:
//                             // case CNT_ALAR_3: // case CNT_ALAR_4:
//                             {

                            
//                             }break;
                        
//                             case CNT_BACK_1: case CNT_BACK_2: 
//                             // case CNT_BACK_3: // case CNT_BACK_4: 
//                             {
// //                                 LCD_SetCursor(1, 0);
// //                                 _delay_us(30);
// //                                 LCD_Msg2LCD(" SET ALARMA      ");
// //                             
// //                                 LCD_SetCursor(2, 0);
// //                                 _delay_us(30);
// //                                 LCD_Msg2LCD("   V  ");
// //                             
// //                                 // si se presiona el eje cambio al modo 
// //                                 if (enco_bot == APRETADO && enco_bot_ant == SUELTO)
// //                                 {
// //                                     modo_seteo = ESPERA_ORDEN;
// //                                     // hacer que vuelva a la primera funcion XD
// //                                     flg_back = 1;
// //                                     // set_ = RESET;
// //                                 }enco_bot_ant = enco_bot;
//                             }break;
//                         }
//                         tiempo = get_time() + MUXomg;
//                     }



//                 }

//                 if (n_button != APRETADO && est_ant_bot != APRETADO)
//                 {
//                     // if (n_button != APRETADO && BOTON_1) numer_show ++;
//                     // if (n_button != APRETADO && BOTON_2) numer_show --;
//                     if (n_button != APRETADO && BOTON_4) flg_back = 1;;
//                 }est_ant_bot = n_button;

//             }


// uint8_t vuelta()
// {
//     return flg_back;
// }