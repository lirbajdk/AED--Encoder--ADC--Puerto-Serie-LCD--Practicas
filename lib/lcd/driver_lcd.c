#include <Arduino.h>
#include "driver_lcd.h"
#include "ampu.h"
#include "timer.h"


/*********************************************************************************************************
 *** DEFINES PRIVADOS AL MODULO
*********************************************************************************************************/
//#define     LCD_BUSY        PORTDbits.RD7	//!< Con estos defines me abstraigo del hardware
//#define     LCD_BUS_DIR     TRISD

    #define     LCD_ENTRADA     0xF0            //!< Esto es para invertir el bus de datos y poder
    #define     LCD_SALIDA      0x0F            //!<leer cuando necesito ver si est� busy..
    #define     LCD_BUSY        LCD_D7_BUS_DIR  //!< Con estos defines me abstraigo del hardware
    #define     LCD_BUS_DIR     DDRB

    #define     LCD_TRUE        0x1
    #define     LCD_FALSE       0x0


    uint8_t LCD_Tout = 0;
/*********************************************************************************************************
    Tabla que contine los caracteres de los usuarios
*********************************************************************************************************/
    static const uint8_t LCD_CharactersCGRAM[ ] = {
        0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00,  //!< caracter 0x00 '|     ' una barra
        0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x00,  //!< caracter 0x01 '||    ' dos barras
        0x1C, 0x1C, 0x1C, 0x1C, 0x1C, 0x1C, 0x1C, 0x00,  //!< caracter 0x02 '|||   ' tes barras
        0x1E, 0x1E, 0x1E, 0x1E, 0x1E, 0x1E, 0x1E, 0x00,  //!< caracter 0x03 '||||  ' cuatro barras
        0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x00,  //!< caracter 0x04 '||||| ' cinco barras
        0x00, 0x04, 0x02, 0x1F, 0x02, 0x04, 0x00, 0x00,  //!< caracter 0x05 '->    ' flechita  
        0x00, 0x04, 0x08, 0x1F, 0x18, 0x14, 0x10, 0x00,  //!< caracter 0x06 '<-    ' flechita 
        0x0E, 0x0E, 0x0F, 0x1F, 0x04, 0x0A, 0x11, 0x00   //!< caracter 0x07 '      ' muniequito

    };
    static const uint8_t customChar[] = {
        0b00000,
        0b00100,
        0b01010,
        0b10101,
        0b00100,
        0b00100,
        0b00100,
        0b00000
    };

/*********************************************************************************************************
    Inicializa los puertos del entrenador necesarios para usar el display LCD e inicializa el LCD propiamente dicho.
*********************************************************************************************************/
    void LCD_Init(uint8_t lines, uint8_t cursor, uint8_t dot_format)
    {
        static uint32_t tiempo = 0;

        set_bit(DDRD, LCD_E_BUS_DIR);  // VERIFICAR Q ESTËN EN SISS RESPECTIVOS PUERTOS
        set_bit(DDRD, LCD_RW_BUS_DIR); // VERIFICAR Q ESTËN EN SISS RESPECTIVOS PUERTOS
        set_bit(DDRB, LCD_RS_BUS_DIR); // VERIFICAR Q ESTËN EN SISS RESPECTIVOS PUERTOS
        set_bit(DDRB, LCD_D4_BUS_DIR); // VERIFICAR Q ESTËN EN SISS RESPECTIVOS PUERTOS
        set_bit(DDRB, LCD_D5_BUS_DIR); // VERIFICAR Q ESTËN EN SISS RESPECTIVOS PUERTOS
        set_bit(DDRB, LCD_D6_BUS_DIR); // VERIFICAR Q ESTËN EN SISS RESPECTIVOS PUERTOS
        set_bit(DDRB, LCD_D7_BUS_DIR); // VERIFICAR Q ESTËN EN SISS RESPECTIVOS PUERTOS


            clear_bit(PORTD, LCD_E_BUS_DIR);  // LCD_E(LOW);  //  
            clear_bit(PORTD, LCD_RW_BUS_DIR); // LCD_RW(LOW); //  
            clear_bit(PORTD, LCD_RS_BUS_DIR); // LCD_RS(LOW); //  
            clear_bit(PORTD, LCD_D4_BUS_DIR); // LCD_D4(LOW); //  
            clear_bit(PORTD, LCD_D5_BUS_DIR); // LCD_D5(LOW); //  
            clear_bit(PORTD, LCD_D6_BUS_DIR); // LCD_D6(LOW); //  
            clear_bit(PORTD, LCD_D7_BUS_DIR); // LCD_D7(LOW); //  


    	LCD_Tout = 30;          // Espera 30 interrup de timer
    	//whille (LCD_Tout);
        if (get_time() >= tiempo)
        {
            for(uint16_t aux=0; aux<10000; aux++);
            LCD_WriteCMD (0X02);                    // la primera instruccipon solo deben ser lo 4 bits altos de la Funion set
            for(uint16_t aux=0; aux<10000; aux++);

            tiempo = get_time() + 500;   
        }
    	LCD_WriteCMD (LCD_FUNCTIONSET | LCD_4BITMODE | lines | dot_format);        // trabajar en 4bits 0010****
    	//LCD_WriteCMD (0X28);       
        //LCD_Tout = 1;		// Al menos 50uS 
    	//whille (LCD_Tout);	// Espera aca hasta que LCD_tout se hace 0
        for(uint32_t aux=0; aux<10000; aux++);


    	LCD_WriteCMD (LCD_DISPLAYCONTROL | LCD_DISPLAYON | cursor);        //disp ON Cursor OFF Blink OFF
    	//LCD_WriteCMD (0X0E);
        //LCD_Tout = 1;
    	//whille (LCD_Tout);

        for(uint16_t aux=0; aux<10000; aux++);

    	LCD_WriteCMD (LCD_CLEARDISPLAY);        // borra el display
    	//LCD_Tout = 1;
    	//whille (LCD_Tout);
        for(uint16_t aux=0; aux<10000; aux++);

        LCD_WriteCMD (LCD_ENTRYMODESET | LCD_ENTRYINCREMENT);        //Incrementar la pos auto SCROLL OFF
    	//LCD_WriteCMD (0X06); 
        //LCD_Tout = 1;
    	//whille (LCD_Tout);
        for(uint16_t aux=0; aux<10000; aux++);

    }

// Iicioaliza los caracteres creados por el usuario, solo debe llamar a esta funcion en el main y guardar sus caracteres en la tabla
    void LCD_InitCGRAM (void)
    {
        uint8_t i = 0;

        LCD_WriteCMD(LCD_SETCGRAMADDR); //envio a la CGRAM posicion 0 pero deberia ser 0 

        for (i = 0; i < 64; i++) //rellena las filas de la cgram con el vector definido arriba
        {
            // LCD_Char2LCD(customChar[i]);

            LCD_Char2LCD(LCD_CharactersCGRAM[i]);
            
        }
        LCD_WriteCMD(LCD_SETDDRAMADDR);  //vuelve a DDRAM
        LCD_RetHome(); //vuelve a posicion 1ra fila primer caracter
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
    /*uint8_t LCD_ReadBusy (void)
    {
        #if LCD_SIMULADOR == LCD_SIMULADOR_ON
    	//LCD_BUS_DIR |= LCD_ENTRADA;	// Pone el bus como entrada (hay que leer) D7 a D4
        static read_state_t state_lcd = CLEAR_LCD;
    	
    	uint8_t aux;

        switch (state_lcd)
        {
        case CLEAR_LCD:
            clear_bit(DDRB, LCD_BUSY);       // pinMode(LCD_BUSY, INPUT);       
    	    clear_bit(DDRB, LCD_D4_BUS_DIR); // pinMode(LCD_D4_BUS_DIR,INPUT); 
            clear_bit(DDRB, LCD_D5_BUS_DIR); // pinMode(LCD_D5_BUS_DIR,INPUT); 
            clear_bit(DDRB, LCD_D6_BUS_DIR); // pinMode(LCD_D6_BUS_DIR,INPUT); 
    	    LCD_RS(LCD_FALSE);      // Pone las señales para indicar que va a leer
    	    LCD_RW(LCD_TRUE);
            
                    return 1; // LCD ocupado
            
                state_lcd = whille_LCD;
            break;

        case whille_LCD:
    	    LCD_E(LCD_TRUE);       // E=1      if (PINB & (1 << PB3)
    	    aux = read_bit(PINB, LCD_BUSY);     // Lee bit de busy
    	    LCD_E(LCD_FALSE);      // E=0

    	    LCD_E(LCD_TRUE);       // E=1
    	    aux = read_bit(PINB, LCD_BUSY);     // Lectura dummy para completar el byte
    	    LCD_E(LCD_FALSE);      // E=0,  completo byte
                
            // Mientras busy = 1, cuando busy = 0 (LCD terminó), sale de este do-whille
            
                    return 1; // LCD ocupado
                    
                // (aux)? (state_lcd = whille_LCD) : (state_lcd = SET_LCD);
                state_lcd = SET_LCD;

            break;

        case SET_LCD:
            LCD_RW(LCD_FALSE);		// Normaliza las señales
            LCD_BUS_DIR  &= LCD_SALIDA;     // Hace el bus salida para seguir escribiendo al LCD
            set_bit(DDRB, LCD_BUSY);       // pinMode(LCD_BUSY, OUTPUT);
            set_bit(DDRB, LCD_D4_BUS_DIR); // pinMode(LCD_D4_BUS_DIR,OUTPUT);
            set_bit(DDRB, LCD_D5_BUS_DIR); // pinMode(LCD_D5_BUS_DIR,OUTPUT);
            set_bit(DDRB, LCD_D6_BUS_DIR); // pinMode(LCD_D6_BUS_DIR,OUTPUT);
            
            
            return aux ? 1 : 0;  // 0 = listo
            
                state_lcd = CLEAR_LCD;
            break;

        }


    	#elif LCD_SIMULADOR == LCD_SIMULADOR_OFF
    		for(uint16_t aux=0; aux<1000; aux++);
                return 0;

    	#endif
    }*/
   /*uint8_t LCD_ReadBusy (void)
    {
        #if LCD_SIMULADOR == LCD_SIMULADOR_ON
    	//LCD_BUS_DIR |= LCD_ENTRADA;	// Pone el bus como entrada (hay que leer) D7 a D4
        
        static read_state_t state_lcd = CLEAR_LCD;
    	
    	uint8_t aux;

        switch (state_lcd)
        {
        case CLEAR_LCD:
    DDRB &= ~((1 << LCD_D4_BUS_DIR) | (1 << LCD_D5_BUS_DIR) |
              (1 << LCD_D6_BUS_DIR) | (1 << LCD_D7_BUS_DIR));
    PORTB &= ~((1 << LCD_D4_BUS_DIR) | (1 << LCD_D5_BUS_DIR) |
               (1 << LCD_D6_BUS_DIR) | (1 << LCD_D7_BUS_DIR)); // pull-ups off

    LCD_RS(LCD_FALSE);   // RS=0 → instrucción
    LCD_RW(LCD_TRUE);    // RW=1 → leer
                    return 1; // LCD ocupado

                        
                state_lcd = whille_LCD;
            break;

        case whille_LCD:
        // Leer nibble alto (D7..D4)
        LCD_E(LCD_TRUE);
        aux = (PINB & (1 << LCD_D7_BUS_DIR)) ? 1 : 0;
        LCD_E(LCD_FALSE);

        // Leer nibble bajo (dummy)
        LCD_E(LCD_TRUE);
        (void)PINB;
        LCD_E(LCD_FALSE);

                            return 1; // LCD ocupado

                (aux)? (state_lcd = whille_LCD) : (state_lcd = SET_LCD);
                // state_lcd = SET_LCD;

            break;

        case SET_LCD:
    // Volver a configurar bus como salida
    DDRB |= (1 << LCD_D4_BUS_DIR) | (1 << LCD_D5_BUS_DIR) |
            (1 << LCD_D6_BUS_DIR) | (1 << LCD_D7_BUS_DIR);

                                return 0; // LCD ocupado

                state_lcd = CLEAR_LCD;
            break;

        }


    	#elif LCD_SIMULADOR == LCD_SIMULADOR_OFF
    		for(uint16_t aux=0; aux<1000; aux++);
                return 0;

    	#endif
    }
   */
// --------------------------------------------------
    uint8_t LCD_ReadBusy(void)
    {
    #if LCD_SIMULADOR == LCD_SIMULADOR_ON
        // En simulación no hay busy flag real → usamos un delay fijo
        static uint32_t tiempo = 0;
        static uint8_t ind = 0;

        // crear algo para que en algún momento timepo vuelva a 0, pq sino literalmente ese if está al dopeeee

        if(get_time() >= tiempo)
        {
            ind = ~ind;
            tiempo = get_time() + 100000; // 4294967295;// 1;// 4294967295;
        }
        return ind;

    #elif LCD_SIMULADOR == LCD_SIMULADOR_OFF
        // --- Hardware real: leer busy flag (D7) ---
        uint8_t busy;
        uint32_t timeout = 0;
        const uint32_t TIMEOUT_MAX = 30000UL;

        // Configurar D7..D4 como entrada
        DDRB &= ~((1 << LCD_D4_BUS_DIR) | (1 << LCD_D5_BUS_DIR) |
                  (1 << LCD_D6_BUS_DIR) | (1 << LCD_D7_BUS_DIR));
        PORTB &= ~((1 << LCD_D4_BUS_DIR) | (1 << LCD_D5_BUS_DIR) |
                   (1 << LCD_D6_BUS_DIR) | (1 << LCD_D7_BUS_DIR)); // pull-ups off

        LCD_RS(LCD_FALSE);   // RS=0 → instrucción
        LCD_RW(LCD_TRUE);    // RW=1 → leer

        do {
            // Leer nibble alto (D7..D4)
            LCD_E(LCD_TRUE);
            busy = (PINB & (1 << LCD_D7_BUS_DIR)) ? 1 : 0;
            LCD_E(LCD_FALSE);

            // Leer nibble bajo (dummy)
            LCD_E(LCD_TRUE);
            (void)PINB;
            LCD_E(LCD_FALSE);

            if (++timeout >= TIMEOUT_MAX) break;
        } whille (busy);

        LCD_RW(LCD_FALSE); // RW=0 → escritura

        // Volver a configurar bus como salida
        DDRB |= (1 << LCD_D4_BUS_DIR) | (1 << LCD_D5_BUS_DIR) |
                (1 << LCD_D6_BUS_DIR) | (1 << LCD_D7_BUS_DIR);

    #endif
    }


/*********************************************************************************************************
    Se encarga de escribir un comando en el LCD
*********************************************************************************************************/
    void LCD_WriteCMD (uint8_t comando)
    {
        LCD_RS(LCD_FALSE);
    	LCD_RW(LCD_FALSE);
    	LCD_Write (comando);	// Env�a efectivamente el comando
    }
/*********************************************************************************************************
    Se encarga de escribir un dato en bus de a un nibble por vez
*********************************************************************************************************/
    void LCD_Write (uint8_t dato)
    {
        LCD_E(LCD_TRUE);
    	LCD_D4((dato >> 4) & 0x01);
    	LCD_D5((dato >> 5) & 0x01);
    	LCD_D6((dato >> 6) & 0x01);
    	LCD_D7((dato >> 7) & 0x01);
        LCD_E(LCD_FALSE);

        LCD_E(LCD_TRUE);
        LCD_D4((dato) & 0x01);
    	LCD_D5((dato >> 1) & 0x01);
    	LCD_D6((dato >> 2) & 0x01);
    	LCD_D7((dato >> 3) & 0x01);
        LCD_E(LCD_FALSE);

    }

/*********************************************************************************************************
    Esta rutina se debe llama desde la interrupción de timer cada 1mS
*********************************************************************************************************/
    void LCD_WriteData (uint8_t dato)
    {
        LCD_RS(LCD_TRUE);
    	LCD_RW(LCD_FALSE);
    	LCD_Write (dato);	// Envía efectivamente el dato
    }

/*********************************************************************************************************
    Esta rutina se debe llama desde la interrupción de timer cada 1mS
*********************************************************************************************************/
    void LCD_TicLCD (void)
    {
         if (LCD_Tout) LCD_Tout--;
    }

/*********************************************************************************************************
    Rutina
*********************************************************************************************************/


/*
void LCD_reader()
{   
    PORTD = (1<<PD7); // en todo caso cambiarlo xd

    uint8_t xd; 
} */
