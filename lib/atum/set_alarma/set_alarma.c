/*
/*********************************************************************************************************
 ****------INCLUDES-----
*********************************************************************************************************/
    #include "timer.h"
    #include "set_alarma.h"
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
//  *! ***------SETEO ESPECIFICO ALARMAS-----
// *****************************************************************************************************/

//     /*************************************************************************************************
//         ELECCIÓN DE CUAL NIVEL DE ALARMA Y CUANTO
//     *************************************************************************************************/
//         static uint16_t memoria_set[4] = {0, 0, 0, 0};

//     /*************************************************************************************************
//         ELECCIÓN DE CUAL NIVEL DE ALARMA Y CUANTO
//     *************************************************************************************************/
//                 static int8_t lvl_alar = ALAR_SIN_DEF;
        
//         void elegir_alar(int8_t alar_sup_inf)
//         {
//         // uint16_t n_button = (uint32_t)get_AD(0) * 500 / 1024;
//             uint8_t enco_bot = estado_botn();
//             static uint8_t enco_bot_ant = 0;
//             static int8_t cnfg_alar_ant = 0;
//             static int8_t flag_alar_selec = 0;
//             static uint8_t alar_selec_inf = 0;
//             static uint8_t alar_selec_sup = 0;
//             static int8_t signo = CERO;
//             static int8_t dato_s_i = CERO;
            
//             uint16_t val_enco = signo * enco_get_alar() + memoria_set[dato_s_i];
        
//                     static uint32_t tiempo = 0;
//                     static uint32_t tiempo_confirmacion = 0;
//                     static int8_t flg_tmpo_cnfir = 0;
        
//             if (cnfg_alar_ant != alar_sup_inf)
//                 enco_set_alar(RESET);

        
//             if (get_time() >= tiempo)//&& (numero_g == 0 && corriendo == 1))
//             {
//                 switch (alar_sup_inf)
//                 {
//                     case ALAR_SIN_DEF:
//                     {   
//                         LCD_SetCursor(1,0);
//                         LCD_Msg2LCD( "LVL | INF | SUP " );

//                         switch (flag_alar_selec)
//                         {
//                         case A_SIN_SELEC:
//                             LCD_SetCursor(2,0);
//                             LCD_Msg2LCD("BOT |Nro1 |Nro2  ");
//                             break;
//                         case A_I_SELEC:
//                             LCD_SetCursor(2,0);
//                             LCD_Msg2LCD("BOT | - - |");

//                                 if (alar_selec_sup == SET)
//                                 {
//                                     LCD_SetCursor(2,10);
//                                     LCD_Msg2LCD("| - - ");

//                                     LCD_SetCursor(2,13);
//                                     LCD_Char2LCD(0x01);                                        
//                                 }
                                
//                             LCD_SetCursor(2,7);
//                             LCD_Char2LCD(0x01);

//                             break;
//                         case A_S_SELEC:
//                             LCD_SetCursor(2,10);
//                             LCD_Msg2LCD("| - - ");
    
//                                 if (alar_selec_inf == SET)
//                                 {
//                                     LCD_SetCursor(2,0);
//                                     LCD_Msg2LCD("BOT | - - |");

//                                     LCD_SetCursor(2,7);
//                                     LCD_Char2LCD(0x01);

//                                 }
//                             LCD_SetCursor(2,13);
//                             LCD_Char2LCD(0x01);
//                             break;
//                         }
                        
    
//                     }break;
                
//                     case ALAR_INF:
//                     {   
//                         signo = SIGNO_INF;
//                         dato_s_i = INFERIOR;
//                         if(flg_tmpo_cnfir == 0)
//                         {
//                             LCD_SetCursor(1,0);
//                             LCD_Msg2LCD( "EDIT ALARMA INF: " );
                            
//                             char str_alar_inf[20];
//                             memset(str_alar_inf,0,sizeof(str_alar_inf));
//                                 uint16_t enco_alar_ent = val_enco / 10;      // parte entera
//                                 uint16_t enco_alar_dec = val_enco % 10;     // parte decimal
//                             sprintf(&str_alar_inf[0], " VALOR: %d.%d     ", enco_alar_ent, enco_alar_dec );
//                             LCD_SetCursor(2,0);
//                             _delay_ms(1);
//                             LCD_Msg2LCD( &str_alar_inf[0] );
//                         }

//                         // MEMORIZAR EL VALOR
//                         if (enco_bot == APRETADO && enco_bot_ant == SUELTO && flg_tmpo_cnfir == 0) //si se presiona entonces se confirmó el valor
//                         {
//                             tiempo_confirmacion = get_time() + 1000;
                        
//                             memoria_set[INFERIOR] = val_enco;
                        
//                             LCD_SetCursor(1,0);
//                             LCD_Msg2LCD( "INF CONFIRMADO: " );
                                                        
//                                 flg_tmpo_cnfir = SET;
//                                 enco_set_alar(RESET);
                                
//                                 LCD_SetCursor(2,0);
//                                 LCD_Msg2LCD("BOT |     |     ");
                                
//                         }enco_bot_ant = enco_bot;
//                             if (get_time() > tiempo_confirmacion && flg_tmpo_cnfir == 1)
//                             {
//                                 modo_seteo = SETEO_ALARMAS;
//                                 flag_alar_selec = A_I_SELEC;
//                                 flg_tmpo_cnfir = RESET;
//                                     lvl_alar = RESET;
//                                 alar_selec_inf = SET;
//                             }
//                     }break;

//                     case ALAR_SUP:
//                     {   
//                         signo = SIGNO_SUP;
//                         dato_s_i = SUPERIOR;

//                         if (flg_tmpo_cnfir == 0)
//                         {
                            
//                             LCD_SetCursor(1,0);
//                             LCD_Msg2LCD( "EDIT ALARMA SUP: " );
                            
//                             char str_alar_sup[20];
//                             memset(str_alar_sup,0,sizeof(str_alar_sup));
//                                 uint16_t enco_alar_ent = val_enco / 10;      // parte entera
//                                 uint16_t enco_alar_dec = val_enco % 10;     // parte decimal
//                             sprintf(&str_alar_sup[0], " VALOR: %d.%d     ", enco_alar_ent, enco_alar_dec );
//                             LCD_SetCursor(2,0);
//                             _delay_ms(1);
//                             LCD_Msg2LCD( &str_alar_sup[0] );
                            
//                         }

//                         // MEMORIZAR EL VALOR                    
//                         if (enco_bot == APRETADO && enco_bot_ant == SUELTO && flg_tmpo_cnfir == 0) //si se presiona entonces se confirmó el valor
//                         {
//                         // val_enco = val_set_hyst_sup;
//                             tiempo_confirmacion = get_time() + 1000;
//                                 memoria_set[SUPERIOR] = val_enco;                            

//                             LCD_SetCursor(1,0);
//                             LCD_Msg2LCD( "SUP CONFIRMADO: " );

//                                 flg_tmpo_cnfir = SET;
//                                 enco_set_alar(RESET);

//                                 LCD_SetCursor(2,0);
//                                 LCD_Msg2LCD("BOT |     |     ");
//                         }enco_bot_ant = enco_bot;
//                             if (get_time() > tiempo_confirmacion && flg_tmpo_cnfir == 1)
//                             {
//                                 modo_seteo = SETEO_ALARMAS;
//                                 flag_alar_selec = A_S_SELEC;
//                                 flg_tmpo_cnfir = RESET;
//                                     lvl_alar = RESET;
//                                 alar_selec_sup = SET;
//                             }
//                     }break;
//                 }
//                 tiempo = get_time() + MUXomg;
//             }
//             cnfg_alar_ant = alar_sup_inf;
//         }


        
//         uint16_t mandar_memoria_set()
//         {

//         }

//         uint16_t mandar_modo_set()
//         {
            
//         }