#include <Arduino.h>
#include "manjo_lcd.h"
#include "driver_lcd.h"



void LCD_Char2LCD (uint8_t caracter)
{
    LCD_WriteData (caracter);
	LCD_ReadBusy();
}

void LCD_Msg2LCD (const char* msg)
{
    while (*msg != 0)
    {
		LCD_WriteData(*msg);
		LCD_ReadBusy();
		msg++;
	}
}


void LCD_Clear (void)
{
    LCD_WriteCMD (LCD_CLEARDISPLAY);
	LCD_ReadBusy();
}
   

void LCD_RetHome (void)
{
    LCD_WriteCMD (LCD_RETURNHOME);
	LCD_ReadBusy();
}


void LCD_SetCursor (uint8_t line, uint8_t pos)
{	
	if (pos > 39)
	{
		pos = 0;
	}
	if(line == 2)
	{
		pos +=0x40;
	}
	
    pos |= LCD_SETDDRAMADDR;
    LCD_WriteCMD (pos);
	LCD_ReadBusy();
}


void LCD_Desp2Izq (uint8_t cant)
{
	while(cant)
	{
    	LCD_WriteCMD (LCD_CURSORSHIFT | LCD_DISPLAYMOVE | LCD_MOVELEFT);
		LCD_ReadBusy();
		cant --;
	}
}



void LCD_Desp2Der (uint8_t cant)
{
	while(cant)
	{
    	LCD_WriteCMD (LCD_CURSORSHIFT | LCD_DISPLAYMOVE | LCD_MOVERIGHT);
		LCD_ReadBusy();
		cant --;
	}

}




void LCD_DisplayOff (void)
{
	LCD_WriteCMD(LCD_DISPLAYCONTROL | LCD_DISPLAYOFF);
	LCD_ReadBusy();
}



void LCD_DisplayOn (void)
{
	LCD_WriteCMD(LCD_DISPLAYCONTROL | LCD_DISPLAYON);
	LCD_ReadBusy();
}



void LCD_CursorOff (void) 
{
	LCD_WriteCMD(LCD_DISPLAYCONTROL | LCD_CURSOROFF);
	LCD_ReadBusy();
}



void LCD_CursorOn (void) 
{
	LCD_WriteCMD(LCD_DISPLAYCONTROL | LCD_CURSORON);
	LCD_ReadBusy();
}



void LCD_BlinkOff (void) 
{
	LCD_WriteCMD(LCD_DISPLAYCONTROL | LCD_BLINKOFF);
	LCD_ReadBusy();
}




void LCD_BlinkOfOn (void)
{
	LCD_WriteCMD(LCD_DISPLAYCONTROL | LCD_BLINKON);
	LCD_ReadBusy();
}



void LCD_MoveCursorRight(void)
{
	LCD_WriteCMD(LCD_CURSORSHIFT | LCD_CURSORMOVE | LCD_MOVERIGHT);
	LCD_ReadBusy();
}


void LCD_MoveCursorLeft(void)
{
	LCD_WriteCMD(LCD_CURSORSHIFT | LCD_CURSORMOVE | LCD_MOVELEFT);
	LCD_ReadBusy();
}

