
#ifndef MANJO_LCD_H 
#define MANJO_LCD_H

#ifdef __cplusplus
extern "C" {
#endif
/*********************************************************************************************************
 *** INCLUDES GLOBALES
*********************************************************************************************************/
    
    #include <Arduino.h>


/*********************************************************************************************************
 *** DEFINES GLOBALES
*********************************************************************************************************/
    
    #define     LCD_ENTRADA      0xF0      //!< Nibble alto como entrada
    #define     LCD_SALIDA       0x0F      //!< Nibble alto como salida
    
    #define     LCD_TRUE         0x1
    #define     LCD_FALSE        0x0

    /*****************************************************
     *** Mapeo físico de pines
    *****************************************************/
        // LCD_RS -> D2  (PD2)
        // LCD_RW -> GND (no usado)
        // LCD_EN -> D3  (PD3)
        // LCD_D4 -> D4  (PD4)
        // LCD_D5 -> D5  (PD5)
        // LCD_D6 -> D6  (PD6)
        // LCD_D7 -> D7  (PD7)
        /***************************************
         *** PINES
        ***************************************/
            #define     LCD_RS_BUS_DIR      PB4
            #define     LCD_RS_PORT     PORTB
            #define     LCD_RS_DDR      DDRB

            // #define     LCD_RW_BUS_DIR       PB3
            // #define     LCD_RW_PORT      PORTB
            // #define     LCD_RW_DDR       DDRB

            #define     LCD_E_BUS_DIR       PB3
            #define     LCD_E_PORT      PORTB
            #define     LCD_E_DDR       DDRB

            #define     LCD_D4_BUS_DIR      PD5
            #define     LCD_D4_PORT     PORTD
            #define     LCD_D4_DDR      DDRD

            #define     LCD_D5_BUS_DIR      PD4
            #define     LCD_D5_PORT     PORTD
            #define     LCD_D5_DDR      DDRD

            #define     LCD_D6_BUS_DIR      PD3
            #define     LCD_D6_PORT     PORTD
            #define     LCD_D6_DDR      DDRD

            #define     LCD_D7_BUS_DIR      PD2
            #define     LCD_D7_PORT     PORTD
            #define     LCD_D7_DDR      DDRD

            // #define     LCD_DISPLAY         PORTD	//!< define el puerto dnde esta conectado el bus
        /***************************************
         *** ALTO Y BAJO
        ***************************************/
    
            // #define     LCD_RW(ceroOuno)    ((ceroOuno) ? (set_bit(LCD_RW_PORT, LCD_RW_BUS_DIR)) : (clear_bit(LCD_RW_PORT, LCD_RW_BUS_DIR))) // digitalWrite(LCD_RW_BUS_DIR, ceroOuno)
            #define     LCD_E(ceroOuno)   ((ceroOuno) ? (set_bit(LCD_E_PORT, LCD_E_BUS_DIR)) : (clear_bit(LCD_E_PORT, LCD_E_BUS_DIR)))
            #define     LCD_RS(ceroOuno)  ((ceroOuno) ? (set_bit(LCD_RS_PORT, LCD_RS_BUS_DIR)) : (clear_bit(LCD_RS_PORT, LCD_RS_BUS_DIR)))

            #define     LCD_D4(ceroOuno)  ((ceroOuno) ? (set_bit(LCD_D4_PORT, LCD_D4_BUS_DIR)) : (clear_bit(LCD_D4_PORT, LCD_D4_BUS_DIR)))
            #define     LCD_D5(ceroOuno)  ((ceroOuno) ? (set_bit(LCD_D5_PORT, LCD_D5_BUS_DIR)) : (clear_bit(LCD_D5_PORT, LCD_D5_BUS_DIR)))
            #define     LCD_D6(ceroOuno)  ((ceroOuno) ? (set_bit(LCD_D6_PORT, LCD_D6_BUS_DIR)) : (clear_bit(LCD_D6_PORT, LCD_D6_BUS_DIR)))
            #define     LCD_D7(ceroOuno)  ((ceroOuno) ? (set_bit(LCD_D7_PORT, LCD_D7_BUS_DIR)) : (clear_bit(LCD_D7_PORT, LCD_D7_BUS_DIR)))

            #define     LCD_SIMULADOR_ON     1
            #define     LCD_SIMULADOR_OFF    0

            #define     LCD_SIMULADOR       LCD_SIMULADOR_OFF

    /*****************************************************
     *** COMANDOS LCD
    *****************************************************/
        #define LCD_CLEARDISPLAY        0x01    
        #define LCD_RETURNHOME          0x02
        #define LCD_ENTRYMODESET        0x04 
        #define LCD_DISPLAYCONTROL      0x08 
        #define LCD_CURSORSHIFT         0x10
        #define LCD_FUNCTIONSET         0x20
        #define LCD_SETCGRAMADDR        0x40
        #define LCD_SETDDRAMADDR        0x80

    /*****************************************************
     *** BANDERAS POR MODOS DE ENTRADA DISPLAY
    *****************************************************/
        #define LCD_ENTRYDECREMENT      0x00
        #define LCD_ENTRYINCREMENT      0x02
        #define LCD_ENTRYSHIFTINCREMENT 0x01
        #define LCD_ENTRYSHIFTDECREMENT 0x00
    
    /*****************************************************
     *** BANDERAS POR ON/OFF Y CONTROL DE DISPLAY
    *****************************************************/
        #define LCD_DISPLAYON           0x04
        #define LCD_DISPLAYOFF          0x00
        #define LCD_CURSORON            0x02
        #define LCD_CURSOROFF           0x00
        #define LCD_BLINKON             0x01
        #define LCD_BLINKOFF            0x00

    /*****************************************************
     *** BANDERAS POR SHIFTEO CURSOR/DISPLAY
    *****************************************************/
        #define LCD_DISPLAYMOVE         0x08
        #define LCD_CURSORMOVE          0x00
        #define LCD_MOVERIGHT           0x04
        #define LCD_MOVELEFT            0x00

    /*****************************************************
     *** BANDERAS DE SETO DE FUNCION
    *****************************************************/
        #define LCD_8BITMODE            0x10
        #define LCD_4BITMODE            0x00
        #define LCD_2LINE               0x08
        #define LCD_1LINE               0x00
        #define LCD_5x10DOTS            0x04
        #define LCD_5x8DOTS             0x00

    /*****************************************************
     *** COMANDO Y DATA LCD RS (si es por 4 u 8 bits)
    *****************************************************/
        #define COMMAND                 0
        #define DATA                    1
        #define FOUR_BITS               2

    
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
