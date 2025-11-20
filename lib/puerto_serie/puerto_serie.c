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
 ****------DEFINES-----
*********************************************************************************************************/


/*********************************************************************************************************
 ****------FUNCIONES-----
*********************************************************************************************************/
    volatile int dato, datoih, datoil;
    
    void receptor_transmisor()
    {
      // Iniciar el sensor de temperatura
      init();
    
      serialbegin(9600);
    
      UCSR0B |= (1 << RXCIE0); // habilita las interrupciones de recepcion
                               // del USART

      while (1)
      {
        
        // Leer la temperatura en grados Celsius del primer sensor en el bus (índice 0)
        float tempC = calcular_temperatura();
    
        uint16_t temp = tempC * 100;
    
    
        datoih = ((temp >> 8) & 0xFF);
        datoil = (temp & 0xFF);
    
      }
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
    
    
    