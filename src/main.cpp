#include <Arduino.h>
#include "ampu.h"
#include "atum.h"
#include "adc.h"
#include "encoder.h"
// #include "puerto_serie.h"
#include "manjo_lcd.h"
#include "driver_lcd.h"

// #include "config.h"
// #include "modos.h"
// #include "menu_principal.h"



//-------------AED (Encoder, ADC, Puerto Serie,LCD) Practicas en clase-------------//
// git config --global user.name pablo
// git config --global user.email pablo@mail.com

int main()
{
	/*Inicialización para manejo de ADC*/
		initADC0();
		ADCSRA |= (1 << ADSC);

	/*Inicialización para manejo de ENCODERs*/
		encoder_init();
		pcint_init();

	/*Inicialización para manejo de LCD*/
		LCD_Init(LCD_2LINE, LCD_CURSOROFF, LCD_5x8DOTS);
		config_IO_lcd(); // para la placa, revisar si no se utilizará

	/*Configuración de Puertos*/
		LCD_Clear();
		// config_IO();
		config_timer0();
		LCD_InitCGRAM();

	/*Configuración de Puerto Serie*/
      // init();
    
      // serialbegin(9600);
    
      // UCSR0B |= (1 << RXCIE0); // habilita las interrupciones de recepcion
                               // del USART



		sei();


	while (1)
	{
		asm("NOP"); // ILUVIT
		// mood();
		// menu_principal();

		mood_atum();
	}
}




