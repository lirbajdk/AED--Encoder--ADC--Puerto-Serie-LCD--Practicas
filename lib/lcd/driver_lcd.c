#include <Arduino.h>
#include "driver_lcd.h"
#include "ampu.h"
#include "timer.h"
#include <util/delay.h>


    uint8_t LCD_Tout = 0;
/*********************************************************************************************************
    Tabla que contine los caracteres de los usuarios
*********************************************************************************************************/
    
    static const uint8_t LCD_CharactersCGRAM[6] [64] = 
    {
        /*DMM BARRA */
        {
            0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00,  //!< caracter 0x00 '|     ' una barra
            0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x00,  //!< caracter 0x01 '||    ' dos barras
            0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x00,  //!< caracter 0x02 '|||   ' tes barras
        
            0x00, 0x00, 0x0E, 0x13, 0x14, 0x13, 0x0E, 0x00,  // !< caracter 0x03 PACMAN abierto
            0x00, 0x00, 0x0E, 0x11, 0x13, 0x11, 0x0E, 0x00,  // !< caracter 0x04 PACMAN cerrado

            // 0x1E, 0x1E, 0x1E, 0x1E, 0x1E, 0x1E, 0x1E, 0x00,  //!< caracter 0x03 '||||  ' cuatro barras
            // 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x00,  //!< caracter 0x04 '||||| ' cinco barras

            0x0E, 0x08, 0x0E, 0x02, 0x0E, 0x00, 0x1F, 0x01,  //!< caracter 0x05 5+flecha
            0x0E, 0x0A, 0x0A, 0x0A, 0x0E, 0x00, 0x1F, 0x10,  //!< caracter 0x06 0+flechia
            // 0x00, 0x04, 0x02, 0x1F, 0x02, 0x04, 0x00, 0x00,  //!< caracter 0x05 '->    ' flechita  
            // 0x00, 0x04, 0x08, 0x1F, 0x18, 0x14, 0x10, 0x00,  //!< caracter 0x06 '<-    ' flechita 

            0x00, 0x0E, 0x1F, 0x15, 0x1F, 0x1F, 0x15, 0x00   //!< caracter 0x07 fantasma
            // 0x0E, 0x0E, 0x0F, 0x1F, 0x04, 0x0A, 0x11, 0x00   //!< caracter 0x07 '      ' muniequito
        },
        /* MODOS INDICES PARA BOTONES/ACTUADORES */
        {
            0b11000, 0b11000, 0b00111, 0b01000, 0b01000, 0b01000, 0b01000, 0b00111, // 0x00: I    °C
	        0b11000, 0b11000, 0b00111, 0b00100, 0b00110, 0b00100, 0b00100, 0b00000, // 0x01: II   °F
	        0b01110, 0b01010, 0b01110, 0b00000, 0b00000, 0b00000, 0b00000, 0b00000, // 0x02: III  °
            0b10101, 0b10101, 0b10010, 0b00000, 0b00000, 0b00000, 0b00000, 0b00000, // 0x03: IV
    	    0b00000, 0b01110, 0b10001, 0b10101, 0b10101, 0b10001, 0b01110, 0b00000, // 0x04: circulo raro
            0b00000, 0b00000, 0b01110, 0b10001, 0b10101, 0b10001, 0b01110, 0b00000       
        }
    };

/*********************************************************************************************************
    Inicializa los puertos del entrenador necesarios para usar el display LCD e inicializa el LCD propiamente dicho.
*********************************************************************************************************/
    /*****************************************************
        CONFIGURACIÓN DE LAS SALIDAS.
    *****************************************************/
        void LCD_InitPins(void)
        {
            // Configurar como salidas todos los pines usados por el LCD
            set_bit(LCD_RS_DDR, LCD_RS_BUS_DIR);
            set_bit(LCD_E_DDR,  LCD_E_BUS_DIR );
            set_bit(LCD_D4_DDR, LCD_D4_BUS_DIR);
            set_bit(LCD_D5_DDR, LCD_D5_BUS_DIR);
            set_bit(LCD_D6_DDR, LCD_D6_BUS_DIR);
            set_bit(LCD_D7_DDR, LCD_D7_BUS_DIR);

            // Inicializar en bajo
            clear_bit(LCD_RS_PORT, LCD_RS_BUS_DIR);
            clear_bit(LCD_E_PORT,  LCD_E_BUS_DIR );
            clear_bit(LCD_D4_PORT, LCD_D4_BUS_DIR);
            clear_bit(LCD_D5_PORT, LCD_D5_BUS_DIR);
            clear_bit(LCD_D6_PORT, LCD_D6_BUS_DIR);
            clear_bit(LCD_D7_PORT, LCD_D7_BUS_DIR);
        }
    
    /*****************************************************
        CONFIGURACIÓN DEL ASSCI INICIAL.
    *****************************************************/
        void LCD_Init(uint8_t lines, uint8_t cursor, uint8_t dot_format)
        {
            LCD_InitPins();
            _delay_ms(40);  // Esperar que el LCD arranque

            LCD_WriteCMD(0x33); // inicialización
            LCD_WriteCMD(0x32); // modo 4 bits
            LCD_WriteCMD(0x28 | lines | dot_format); // 2 líneas, 5x8 font
            LCD_WriteCMD(0x0C | cursor); // display ON, cursor según parámetro
            LCD_WriteCMD(0x06); // Incrementar cursor
            LCD_WriteCMD(0x01); // limpiar display
            _delay_ms(2);
        }

    /*****************************************************
        CONFIGURACIÓN DEL CGRAM INICIAL.
        Inicializa los caracteres personalizados en el 
        banco 0.
    *****************************************************/        
        void LCD_InitCGRAM (void)
        {
            uint8_t i = 0;

            LCD_WriteCMD(LCD_SETCGRAMADDR); //envio a la CGRAM posicion 0 pero deberia ser 0 

            for (i = 0; i < 0x40; i++) //rellena las filas de la cgram con el vector definido arriba
                LCD_Char2LCD(LCD_CharactersCGRAM[i]);

            LCD_WriteCMD(LCD_SETDDRAMADDR);  //vuelve a DDRAM
            _delay_us(40);   // agregar
            LCD_RetHome(); //vuelve a posicion 1ra fila primer caracter
        }

    /*****************************************************
        CONFIGURACIÓN DEL CGRAM VARIABLE.
        Al llamar se elige un banco especifico de memoria
        para utilzar ese vector de matriz.
    *****************************************************/
        void LCD_LoadCGRAMBank(uint8_t banco)
        {
            uint8_t i;

            // seguridad: si el banco es mayor que 5, no hacer nada
            if (banco >= 6)
                return;

            // Seleccionamos la dirección base de CGRAM
            LCD_WriteCMD(LCD_SETCGRAMADDR | 0x00); 

            // Cargamos los 64 bytes del banco seleccionado
            for (i = 0; i < 64; i++)
                LCD_Char2LCD(LCD_CharactersCGRAM[banco][i]);

            // Volvemos a DDRAM
            LCD_WriteCMD(LCD_SETDDRAMADDR);
            _delay_us(40);
            LCD_RetHome();
            // return banco;
        }


/*********************************************************************************************************
 *** SEPARACIÓN
*********************************************************************************************************/
/*********************************************************************************************************
 *** SEPARACIÓN
*********************************************************************************************************/


/*********************************************************************************************************
    Se encarga de leer el bit busy
*********************************************************************************************************/
    uint8_t LCD_ReadBusy(void)
    {
    #if LCD_SIMULADOR == LCD_SIMULADOR_ON

        for(uint16_t aux=0; aux<1000; aux++)
        {
            return 1;
        }
        return 0;

    #elif LCD_SIMULADOR == LCD_SIMULADOR_OFF
        
        _delay_ms(2);
        return 1;

    #endif
    }

/*********************************************************************************************************
    Se encarga de escribir un comando en el LCD
*********************************************************************************************************/
    void LCD_WriteCMD (uint8_t comando)
    {
        LCD_RS(LCD_FALSE);
    	// LCD_RW(LCD_FALSE);
    	LCD_Write (comando);	// Env�a efectivamente el comando
        _delay_ms(2);
    }
    
/*********************************************************************************************************
    Se encarga de escribir un dato en bus de a un nibble por vez
*********************************************************************************************************/
    void LCD_Write(uint8_t dato)
    {
        LCD_E(LCD_TRUE);
        LCD_D4((dato >> 4) & 0x01);
        LCD_D5((dato >> 5) & 0x01);
        LCD_D6((dato >> 6) & 0x01);
        LCD_D7((dato >> 7) & 0x01);
        LCD_E(LCD_FALSE);

        LCD_E(LCD_TRUE);
        LCD_D4(dato & 0x01);
        LCD_D5((dato >> 1) & 0x01);
        LCD_D6((dato >> 2) & 0x01);
        LCD_D7((dato >> 3) & 0x01);
        LCD_E(LCD_FALSE);
    }

/*********************************************************************************************************
    Esta rutina se debe llama desde la interrupción de timer cada 1mS
*********************************************************************************************************/
    void LCD_WriteData(uint8_t dato)
    {
        LCD_RS(LCD_TRUE);
        LCD_Write(dato);
        _delay_ms(2);
    }

/*********************************************************************************************************
    Esta rutina se debe llama desde la interrupción de timer cada 1mS
*********************************************************************************************************/
    void LCD_TicLCD (void)
    {
         if (LCD_Tout) LCD_Tout--;
    }
