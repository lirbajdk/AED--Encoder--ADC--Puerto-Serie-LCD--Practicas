#ifndef DRIVER_LCD_H
#define DRIVER_LCD_H

#ifdef __cplusplus
extern "C" {
#endif
/*********************************************************************************************************
 *** INCLUDES GLOBALES
*********************************************************************************************************/

    #include <Arduino.h>
    #include "manjo_lcd.h"

/*********************************************************************************************************
 *** PROTOTIPOS DE FUNCIONES GLOBALES
**********************************************************************************************************/

    void LCD_Init (uint8_t lines, uint8_t cursor, uint8_t dot_format);
    void LCD_InitCGRAM (void);
    void LCD_ReadBusy (void);		
    void LCD_WriteCMD (uint8_t comando);	
    void LCD_Write (uint8_t dato);
    void LCD_WriteData (uint8_t dato);	// Pone se�ales para escribir dato
    void LCD_TicLCD (void);  

#ifdef __cplusplus
}
#endif

#endif 