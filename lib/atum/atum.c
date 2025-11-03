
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
    int8_t temperature(int8_t requested)
    {

    }   

    void adquisidor()
    {
        static int8_t set_temp = 0;
            // static uint8_t corriendo = 0;
            static uint32_t tiempo = 0;
            static int16_t numero_g = 0;
            // static boolean flg_parpadeo = 0;

            //------//------BOTONES------//------//
            uint16_t n_button = (uint32_t)get_AD(0) * 500 / 1024;
            //------//-------------------//------//
            //------//------SENSOR_RTD------//------//
            uint16_t sensor_pt100 = (uint32_t)get_AD(1) * 5000 / 1023; // mV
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
               
            switch (sensor_pt100)
            {
            case UPPER_LEVEL:
                /* code */
                break;
            
            default:
                break;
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




/*tiempo copia del tiempo que crea el desconteo*/
/*
uint16_t descontador_auto_c(uint16_t numero_g)
{ 
    static uint32_t time_stamp = 0;

    if (get_time() > time_stamp)
    {
        time_stamp = get_time() + SPEED_DES;
        numero_g--;
    }
    return numero_g;
}
*/

/*tiempo copia del tiempo para el botón que sube*/
/*

uint16_t subidor_c(uint16_t numero_g)
{ 
    static uint32_t time_stamp = 0;

    // veinte_mas(numero_g);
    if (get_time() > time_stamp)
    {
        time_stamp = get_time() + SPEED_UP;
        numero_g++;
    }
    return numero_g;
}

*/

/*tiempo copia del tiempo para el botón que baja*/
/*
uint16_t bajador_c(uint16_t numero_g)
{ 
    static uint32_t time_stamp = 0;

    // veinte_men(numero_g);
    if (get_time() > time_stamp)
    {
        time_stamp = get_time() + SPEED_DOWN;
        numero_g--;
    }    
    return numero_g;
}
*/

/////////////////////////
/*Es para pasar de 1:00 a 0:59 y no 0:99*/
/*
uint16_t veinte_men_c(uint16_t numero_g)
{
    if ((numero_g / 10) % 10 >= 6)
    {
        numero_g -= 100;
        numero_g += 60;
    }
    return numero_g;
}
*/

/*Es para pasar de 0:59 a 1:00 y no 0:60*/
/*
uint16_t veinte_mas_c(uint16_t numero_g)
{
    if ((numero_g / 10) % 10 >= 6)
    {
        numero_g += 100;
        numero_g -= 60;
    }
    return numero_g;
}*/



mood_atum()
{
    adquisidor_temp();
}