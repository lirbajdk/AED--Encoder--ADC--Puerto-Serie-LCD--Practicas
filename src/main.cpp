#include <Arduino.h>
#include "ampu.h"
#include "adc.h"
#include "encoder.h"

//-------------AED (Encoder, ADC, Puerto Serie,LCD) Practicas en clase-------------//
// git config --global user.name pablo
// git config --global user.email pablo@mail.com
#include "driver_lcd.h"
#include "manjo_lcd.h"

int main()
{
	/*Inicialización para manejo de ADC*/
	// initADC0();
	// ADCSRA |= (1 << ADSC);

	/*Inicialización para manejo de ENCODERs*/
	// encoder_init();
	// pcint_init();

	/*Inicialización para manejo de LCD*/
	LCD_Init(LCD_2LINE, LCD_CURSOROFF, LCD_5x8DOTS);
	config_IO_lcd();

	LCD_Msg2LCD(" P1  P2  P3  P4");
	LCD_SetCursor(2, 0);
	LCD_Msg2LCD(" off off off off");

	/*Configuración de Puertos*/
	// config_IO();
	config_timer0();
	sei();

	while (1)
	{
		asm("NOP"); // ILUVIT
		mood();
	}
}
