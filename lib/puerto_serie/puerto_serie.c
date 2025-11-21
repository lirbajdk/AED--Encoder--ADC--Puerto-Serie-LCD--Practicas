/*********************************************************************************************************
 ****------INCLUDES-----
*********************************************************************************************************/
    #include "timer.h"
    #include "atum.h"
    #include "stdio.h"
    #include "stdlib.h"
    #include <util/delay.h>

/*********************************************************************************************************
 ****------DEFINES-----
*********************************************************************************************************/


/*********************************************************************************************************
 ****------FUNCIONES-----
*********************************************************************************************************/
    volatile int dato, datoih, datoil;
    
    void receptor_transmisor()
    {
        // Leer la temperatura en grados Celsius del primer sensor en el bus (índice 0)
        float tempC = calcular_temperatura();
    
        uint16_t temp = tempC * 100;
    
    
        datoih = ((temp >> 8) & 0xFF);
        datoil = (temp & 0xFF);
    
    }
    
    ISR(USART_RX_vect)
    {
      uint8_t datoser;
      datoser = serialread();
      if (datoser == 'S')
      {
        serialwrite(datoih);
        serialwrite(datoil);
      }
    }
    
    
    