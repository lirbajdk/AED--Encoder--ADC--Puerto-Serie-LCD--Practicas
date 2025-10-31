
#ifndef MANJO_LCD_H 
#define MANJO_LCD_H

#ifdef __cplusplus
extern "C" {
#endif
/*********************************************************************************************************
 *** INCLUDES GLOBALES
*********************************************************************************************************/

    #include <Arduino.h>

// LCD Commands
// ---------------------------------------------------------------------------
    #define LCD_CLEARDISPLAY        0x01    
    #define LCD_RETURNHOME          0x02
    #define LCD_ENTRYMODESET        0x04 
    #define LCD_DISPLAYCONTROL      0x08 
    #define LCD_CURSORSHIFT         0x10
    #define LCD_FUNCTIONSET         0x20
    #define LCD_SETCGRAMADDR        0x40
    #define LCD_SETDDRAMADDR        0x80

// flags for display entry mode
// ---------------------------------------------------------------------------
    #define LCD_ENTRYDECREMENT      0x00
    #define LCD_ENTRYINCREMENT      0x02
    #define LCD_ENTRYSHIFTINCREMENT 0x01
    #define LCD_ENTRYSHIFTDECREMENT 0x00

// flags for display on/off and cursor control
// ---------------------------------------------------------------------------
    #define LCD_DISPLAYON           0x04
    #define LCD_DISPLAYOFF          0x00
    #define LCD_CURSORON            0x02
    #define LCD_CURSOROFF           0x00
    #define LCD_BLINKON             0x01
    #define LCD_BLINKOFF            0x00

// flags for display/cursor shift
// ---------------------------------------------------------------------------
    #define LCD_DISPLAYMOVE         0x08
    #define LCD_CURSORMOVE          0x00
    #define LCD_MOVERIGHT           0x04
    #define LCD_MOVELEFT            0x00

// flags for function set
// ---------------------------------------------------------------------------
    #define LCD_8BITMODE            0x10
    #define LCD_4BITMODE            0x00
    #define LCD_2LINE               0x08
    #define LCD_1LINE               0x00
    #define LCD_5x10DOTS            0x04
    #define LCD_5x8DOTS             0x00


// Define COMMAND and DATA LCD Rs (used by send method).
// ---------------------------------------------------------------------------
    #define COMMAND                 0
    #define DATA                    1
    #define FOUR_BITS               2


    #define LCD_RS_BUS_DIR PB4      // PB0
    #define LCD_RS_BUS_PORT PORTB      // PB0

    #define LCD_E_BUS_DIR  PB3      // PD6
    #define LCD_E_BUS_PORT  PORTB      // PD6
    
    #define LCD_RW_BUS_DIR PD7      // PD7
    #define LCD_RW_BUS_PORT PORTD      // PD7
    
    #define LCD_D4_BUS_DIR PD5      // PB1
    #define LCD_D4_BUS_PORT PORTD      // PB1
    
    #define LCD_D5_BUS_DIR PD4      // PB2
    #define LCD_D5_BUS_PORT PORTD      // PB2
    
    #define LCD_D6_BUS_DIR PD3      // PB3
    #define LCD_D6_BUS_PORT PORTD      // PB3
    
    #define LCD_D7_BUS_DIR PD2      // PB4
    #define LCD_D7_BUS_PORT PORTD      // PB4
    
    
    #define     LCD_DISPLAY         PORTB	//!< define el puerto dnde esta conectado el bus

    #define      LCD_E(ceroOuno)    ((ceroOuno) ? (set_bit(LCD_E_BUS_PORT, LCD_E_BUS_DIR))  :  (clear_bit(LCD_E_BUS_PORT, LCD_E_BUS_DIR)))  // digitalWrite(LCD_E_BUS_DIR,  ceroOuno)	
    #define     LCD_RW(ceroOuno)    ((ceroOuno) ? (set_bit(LCD_RW_BUS_PORT, LCD_RW_BUS_DIR)) : (clear_bit(LCD_RW_BUS_PORT, LCD_RW_BUS_DIR))) // digitalWrite(LCD_RW_BUS_DIR, ceroOuno)
    #define     LCD_RS(ceroOuno)    ((ceroOuno) ? (set_bit(LCD_RS_BUS_PORT, LCD_RS_BUS_DIR)) : (clear_bit(LCD_RS_BUS_PORT, LCD_RS_BUS_DIR)))
    #define     LCD_D4(ceroOuno)    ((ceroOuno) ? (set_bit(LCD_D4_BUS_PORT, LCD_D4_BUS_DIR)) : (clear_bit(LCD_D4_BUS_PORT, LCD_D4_BUS_DIR))) // digitalWrite(LCD_D4_BUS_DIR, ceroOuno)
    #define     LCD_D5(ceroOuno)    ((ceroOuno) ? (set_bit(LCD_D5_BUS_PORT, LCD_D5_BUS_DIR)) : (clear_bit(LCD_D5_BUS_PORT, LCD_D5_BUS_DIR))) // digitalWrite(LCD_D5_BUS_DIR, ceroOuno)
    #define     LCD_D6(ceroOuno)    ((ceroOuno) ? (set_bit(LCD_D6_BUS_PORT, LCD_D6_BUS_DIR)) : (clear_bit(LCD_D6_BUS_PORT, LCD_D6_BUS_DIR))) // digitalWrite(LCD_D6_BUS_DIR, ceroOuno)
    #define     LCD_D7(ceroOuno)    ((ceroOuno) ? (set_bit(LCD_D7_BUS_PORT, LCD_D7_BUS_DIR)) : (clear_bit(LCD_D7_BUS_PORT, LCD_D7_BUS_DIR))) // digitalWrite(LCD_D7_BUS_DIR, ceroOuno)



    #define     LCD_SIMULADOR_ON     1
    #define     LCD_SIMULADOR_OFF    0

    #define     LCD_SIMULADOR       LCD_SIMULADOR_OFF
    
/*********************************************************************************************************
 *** PROTOTIPOS DE FUNCIONES GLOBALES
**********************************************************************************************************/

    void LCD_Char2LCD (uint8_t caracter);
    void LCD_Msg2LCD (const char* msg);    

    void LCD_Character (uint8_t caracter);
    void LCD_message (const char* msg);

    void LCD_Clear (void);	
    void LCD_RetHome (void);	
    void LCD_SetCursor (uint8_t line, uint8_t pos);                     
    void LCD_Desp2Izq (uint8_t cant);
    void LCD_Desp2Der (uint8_t cant);
    void LCD_DisplayOff (void);
    void LCD_DisplayOn (void);
    void LCD_BlinkOfOn (void);
    void LCD_BlinkOff (void);
    void LCD_CursorOn (void);
    void LCD_CursorOff (void);
    void LCD_MoveCursorRight(void);
    void LCD_MoveCursorLeft(void);


#ifdef __cplusplus
}
#endif


#endif /* MANJO_LCD_H */
