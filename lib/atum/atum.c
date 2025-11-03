
/*********************************************************************************************************
 ****------INCLUDES-----
*********************************************************************************************************/
    #include "timer.h"
    #include "adc.h"
    #include "atum.h"
    #include "driver_lcd.h"
    #include "manjo_lcd.h"
    #include "stdio.h"
    #include "stdlib.h"
    #include <util/delay.h>

/*********************************************************************************************************
 ****------MENÚ_ADQUISIDOR-----
*********************************************************************************************************/
    // int8_t temperature(int8_t requested){}   
    /*void seteo_temp()
    {
        static botot_t botot = BOTOT_SET;
        uint16_t n_button = (uint32_t)get_AD(0) * 500 / 1024;
        static uint16_t est_ant_bot = 0;
        // static uint16_t est_ant_bot1 = 0;
        uint16_t pote = (uint32_t)get_AD(4) * 500 / 1024;

                        if (n_button != APRETADO)
                        {
    
                                //if (corriendo != STOP_AFTER_T_RUN)
                                //{  
                                    if (n_button != APRETADO && BOTON_1) botot = BOTOT_1;
                                    if (n_button != APRETADO && BOTON_2) botot = BOTOT_2;
                                //}

                            if (n_button != APRETADO && BOTON_3) botot = BOTOT_3; //boto = BOTO_3;
                            if (n_button != APRETADO && BOTON_4) botot = BOTOT_4;

                        }est_ant_bot = n_button;


        switch (botot) // sistema para los botones
        {
        case BOTOT_SET: // Etapa de seteo para preguntar cual boto se debe accionar
        {
            //multiplex_secuen(122223, SEC_3, pote);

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

    }*/
    /*****************************************************
     ****------MEDIDOR/RANGOS/TEMPERATURA-----
    *****************************************************/
        void adquisidor_temp()
        {
            static sensor_rtd_t pt100_estado = 0;

            static int8_t set_temp = 0;
                // static uint8_t corriendo = 0;
                static uint32_t tiempo = 0;
                static int16_t numero_g = 0;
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
                

                
                char str_cnt[20];
                memset(str_cnt,0,sizeof(str_cnt));
                sprintf(&str_cnt[0], " TIMER: %d s     ", numero_g );
                LCD_SetCursor(1,0);
                _delay_ms(2);
                LCD_Msg2LCD( &str_cnt[0] );
                
                tiempo = get_time() + MUXomg;   
            }




        }




void mood_atum()
{
    adquisidor_temp();

        select_ADC_ch(0);

}