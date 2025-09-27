#include <Arduino.h>
#include "manjo_lcd.h"

#include "driver_lcd.h"
/*********************************************************************************************************
*********************************************************************************************************/

/*********************************************************************************************************
	Escribe un carácter ASCII en la posición actual del cursor del LCD
*********************************************************************************************************/
	void LCD_Char2LCD (uint8_t caracter)
	{
	    LCD_WriteData (caracter);
	    LCD_ReadBusy();
	}

/*********************************************************************************************************
	Escribe una cadena de texto completa en el LCD
	Recorre el string hasta encontrar el terminador '\0'
*********************************************************************************************************/
	void LCD_Msg2LCD (const char* msg)
	{
	    while (*msg != 0)
	    {
	        if(LCD_ReadBusy())
			{
				LCD_WriteData(*msg);
				msg++;
			}
			
	        // LCD_ReadBusy();
	    }
	}

/*********************************************************************************************************
	Borra todo el contenido del LCD y retorna el cursor al inicio (0,0)
*********************************************************************************************************/
	void LCD_Clear (void)
	{
	    LCD_WriteCMD (LCD_CLEARDISPLAY);
	    LCD_ReadBusy();
	}

/*********************************************************************************************************
	Retorna el cursor a la posición inicial (0,0) sin borrar el display
*********************************************************************************************************/
	void LCD_RetHome (void)
	{
	    LCD_WriteCMD (LCD_RETURNHOME);
	    LCD_ReadBusy();
	}

/*********************************************************************************************************
	Posiciona el cursor en la columna 'pos' de la línea 'line'
	Línea 1 → dirección base 0x00, Línea 2 → dirección base 0x40
	Si la posición es mayor a 39, se fuerza a 0
*********************************************************************************************************/
	void LCD_SetCursor (uint8_t line, uint8_t pos)
	{	
	    if (pos > 39)	pos = 0;
	    if(line == 2)	pos += 0x40;
	
	    pos |= LCD_SETDDRAMADDR;
	    LCD_WriteCMD (pos);
	    LCD_ReadBusy();
	}

/*********************************************************************************************************
	Desplaza todo el contenido del display 'cant' posiciones a la izquierda
*********************************************************************************************************/
	void LCD_Desp2Izq (uint8_t cant)
	{
	    while(cant)
	    {
	        LCD_WriteCMD (LCD_CURSORSHIFT | LCD_DISPLAYMOVE | LCD_MOVELEFT);
	        LCD_ReadBusy();
	        cant --;
	    }
	}

/*********************************************************************************************************
	Desplaza todo el contenido del display 'cant' posiciones a la derecha
*********************************************************************************************************/
	void LCD_Desp2Der (uint8_t cant)
	{
	    while(cant)
	    {
			if(LCD_ReadBusy())
			{

				LCD_WriteCMD (LCD_CURSORSHIFT | LCD_DISPLAYMOVE | LCD_MOVERIGHT);
	        	cant--;
			}
	    }
	}

/*********************************************************************************************************
	Apaga el display (no borra su contenido en memoria)
*********************************************************************************************************/
	void LCD_DisplayOff (void)
	{
	    LCD_WriteCMD(LCD_DISPLAYCONTROL | LCD_DISPLAYOFF);
	    LCD_ReadBusy();
	}

/*********************************************************************************************************
	Enciende el display y muestra el contenido en memoria
*********************************************************************************************************/
	void LCD_DisplayOn (void)
	{
	    LCD_WriteCMD(LCD_DISPLAYCONTROL | LCD_DISPLAYON);
	    LCD_ReadBusy();
	}

/*********************************************************************************************************
	Apaga el cursor fijo (el guion bajo)
*********************************************************************************************************/
	void LCD_CursorOff (void) 
	{
	    LCD_WriteCMD(LCD_DISPLAYCONTROL | LCD_CURSOROFF);
	    LCD_ReadBusy();
	}

/*********************************************************************************************************
	Enciende el cursor fijo (guion bajo en la posición actual)
*********************************************************************************************************/
	void LCD_CursorOn (void) 
	{
	    LCD_WriteCMD(LCD_DISPLAYCONTROL | LCD_CURSORON);
	    LCD_ReadBusy();
	}

/*********************************************************************************************************
	Desactiva el parpadeo del cursor
*********************************************************************************************************/
	void LCD_BlinkOff (void) 
	{
	    LCD_WriteCMD(LCD_DISPLAYCONTROL | LCD_BLINKOFF);
	    LCD_ReadBusy();
	}

/*********************************************************************************************************
	Activa el cursor parpadeante en la posición actual
*********************************************************************************************************/
	void LCD_BlinkOfOn (void)   // <-- recomendable renombrar a LCD_BlinkOn
	{
	    LCD_WriteCMD(LCD_DISPLAYCONTROL | LCD_BLINKON);
	    LCD_ReadBusy();
	}

/*********************************************************************************************************
	Mueve el cursor una posición a la derecha
	(no desplaza el texto)
*********************************************************************************************************/
	void LCD_MoveCursorRight(void)
	{
	    LCD_WriteCMD(LCD_CURSORSHIFT | LCD_CURSORMOVE | LCD_MOVERIGHT);
	    LCD_ReadBusy();
	}

/*********************************************************************************************************
	Mueve el cursor una posición a la izquierda
	(no desplaza el texto)
*********************************************************************************************************/
	void LCD_MoveCursorLeft(void)
	{
	    LCD_WriteCMD(LCD_CURSORSHIFT | LCD_CURSORMOVE | LCD_MOVELEFT);
	    LCD_ReadBusy();
	}

/*********************************************************************************************************
*********************************************************************************************************/




