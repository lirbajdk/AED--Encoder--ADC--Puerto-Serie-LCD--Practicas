
/*********************************************************************************************************
    INCLUDES
*********************************************************************************************************/
    #include "timer.h"
    #include "driver_lcd.h"
    #include "puerto_serie.h"

/*********************************************************************************************************
    GLUT
*********************************************************************************************************/

/*********************************************************************************************************
    TIEMPO
*********************************************************************************************************/
    uint32_t tiempo=0;
    const char* data;
    // data = msg;
    
/*********************************************************************************************************
    OBTIENE/LEE EL TIEMPO (contador)
*********************************************************************************************************/
    uint32_t get_time(void){
        return tiempo;
    }

/*********************************************************************************************************
    CONFIGURA/REINICIA EL TIEMPO (contador. No usar en lo posible)
*********************************************************************************************************/
    void set_time(uint32_t time){
        tiempo = time;
    }

/*********************************************************************************************************
    RUTINA DEL TIEMPO (simplememte un contador representando el tiempo)
*********************************************************************************************************/
    ISR(TIMER0_COMPA_vect)
    {
        tiempo++;

        LCD_TicLCD();

        ctinc++;
        if(ctinc > CTMAX)
        {
            ctinc=0;

            mi_serial_write(datoih);        // 0
            mi_serial_write(datoil);        // 1
            
            mi_serial_write(hyst_sup_ent);  // 2
            mi_serial_write(hyst_sup_dec);  // 3
            mi_serial_write(hyst_inf_ent);  // 4
            mi_serial_write(hyst_inf_dec);  // 5

            mi_serial_write(alrm_sup_ent);  // 6
            mi_serial_write(alrm_sup_dec);  // 7
            mi_serial_write(alrm_inf_ent);  // 8
            mi_serial_write(alrm_inf_dec);  // 9

            mi_serial_write(set_temp_enth);  // 10
            mi_serial_write(set_temp_entl);  // 11
            mi_serial_write(set_temp_dech);  // 12
            mi_serial_write(set_temp_decl);  // 13

            mi_serial_write(unidad);  // 14
        }

 //**para un supuesto pulsador
/*if(mcr1==1)
         {
            cmr1++; 
            if(cmr1 >250)
            {
                mcr1=0;
                cmr1=0;             
            }  
             
         }*/    

    }

/*********************************************************************************************************
    UN GETTER PARA EL ADC (CREO JASKAJSAJS, igual se podria usar de cualquier ota forma)
*********************************************************************************************************/
    /**************************************/
            uint8_t valor= 0; 

    uint8_t get_valor(void)
    {
        return valor;
    }

/*********************************************************************************************************
    UN SETTER PARA EL ADC (CREO JASKAJSAJS, igual se podria usar de cualquier ota forma)
*********************************************************************************************************/
    void set_valor(uint8_t new_valor)
    {
        valor = new_valor;
    }

