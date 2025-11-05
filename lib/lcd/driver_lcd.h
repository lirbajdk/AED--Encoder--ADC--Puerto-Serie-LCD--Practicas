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
    
    void LCD_InitPins(void);
    void LCD_Init (uint8_t lines, uint8_t cursor, uint8_t dot_format);
    void LCD_InitCGRAM (void);
    void LCD_LoadCGRAMBank(uint8_t a);

    
    uint8_t LCD_ReadBusy (void);	
    // void LCD_ReadBusy (void);	

    void LCD_WriteCMD (uint8_t comando);	

    uint8_t LCD_Msg2LCD_NB(const char* msg);

    void LCD_Write (uint8_t dato);
    void LCD_WriteData (uint8_t dato);	// Pone se�ales para escribir dato
    void LCD_TicLCD (void);  

    uint8_t vela();

/*********************************************************************************************************
 *** PROTOTIPOS DE ESTRUCTURAS
**********************************************************************************************************/

    typedef enum
    {
        CLEAR_LCD,
        WHILE_LCD,
        SET_LCD
    }read_state_t;






#ifdef __cplusplus
}
#endif

#endif 