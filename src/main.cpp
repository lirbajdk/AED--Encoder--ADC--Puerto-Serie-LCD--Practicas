#include <Arduino.h>
#include "ampu.h"
#include "adc.h"
#include "encoder.h"

//-------------AED (Encoder, ADC, Puerto Serie,LCD) Practicas en clase-------------//
//git config --global user.name pablo
//git config --global user.email pablo@mail.com
#include "driver_lcd.h"
#include "manjo_lcd.h"

#define BOT111 2
#define BOT222 3
#define BOT333 4
#define BOT444 5

void setup()
{
	// put your setup code here, to run once:
	pinMode(BOT111, INPUT_PULLUP);
	pinMode(BOT222, INPUT_PULLUP);
	pinMode(BOT333, INPUT_PULLUP);
	pinMode(BOT444, INPUT_PULLUP);
	// LCD_Init(LCD_2LINE,LCD_CURSORON, LCD_5x8DOTS);
	// LCD_InitCGRAM ();

	LCD_Init(LCD_2LINE, LCD_CURSOROFF, LCD_5x8DOTS);
	LCD_Msg2LCD(" P1  P2  P3  P4");
	LCD_SetCursor(2, 0);
	LCD_Msg2LCD(" off off off off");
}

void loop()
{

	if (!digitalRead(BOT111))
	{
		LCD_SetCursor(2, 1);
		LCD_Msg2LCD("on ");
	}
	else
	{
		LCD_SetCursor(2, 1);
		LCD_Msg2LCD("off");
	}

	if (!digitalRead(BOT222))
	{
		LCD_SetCursor(2, 5);
		LCD_Msg2LCD("on ");
	}
	else
	{
		LCD_SetCursor(2, 5);
		LCD_Msg2LCD("off");
	}

	if (!digitalRead(BOT333))
	{
		LCD_SetCursor(2, 9);
		LCD_Msg2LCD("on ");
	}
	else
	{
		LCD_SetCursor(2, 9);
		LCD_Msg2LCD("off");
	}

	if (!digitalRead(BOT444))
	{
		LCD_SetCursor(2, 13);
		LCD_Msg2LCD("on ");
	}
	else
	{
		LCD_SetCursor(2, 13);
		LCD_Msg2LCD("off");
	}
}



/*
int main()
{
  /* Inicialización para manejo de ADC*/
   // initADC0();
   // ADCSRA |= (1 << ADSC);

  /* Inicialización para manejo de ENCODERs*/
   // encoder_init();
   // pcint_init();

  /* Configuración de Puertos* /
   // config_IO();
    config_timer0();
  sei();
  
  while (1)
  {
    asm("NOP"); // ILUVIT
    mood(); 

  }
}

*/