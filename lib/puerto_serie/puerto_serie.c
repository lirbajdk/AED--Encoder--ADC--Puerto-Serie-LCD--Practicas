/*********************************************************************************************************
 ****------INCLUDES-----
*********************************************************************************************************/
    #include "timer.h"
    #include "ver_temperatura.h"
    #include "puerto_serie.h"
    #include "stdio.h"
    #include "stdlib.h"
    #include <util/delay.h>
    #include "memoria_temperatura.h"


/*********************************************************************************************************
 ****------DEFINES-----
*********************************************************************************************************/

/*********************************************************************************************************
 ****------FUNCIONES-----
*********************************************************************************************************/
    // volatile int dato, datoih, datoil;
  
  void receptor_transmisor()
  {
    // Leer la temperatura en grados Celsius del primer sensor en el bus (índice 0)
    float tempC = calcular_temperatura();

    uint16_t temp = tempC * 100;


    datoih = ((temp >> 8) & 0xFF);
    datoil = (temp & 0xFF);

    set_temp_enth = ((get_memoria_temp(MEMORIA_TEMP, ENTERO) >> 8) & 0xFF);
    set_temp_entl = (get_memoria_temp(MEMORIA_TEMP, ENTERO) & 0xFF);

    set_temp_dech = ((get_memoria_temp(MEMORIA_TEMP, DECIMAL_T) >> 8) & 0xFF);
    set_temp_decl = (get_memoria_temp(MEMORIA_TEMP, DECIMAL_T) & 0xFF);


    /// Cargar datos de memoria
    hyst_sup_ent = ((get_memoria_temp(MEMORIA_HYST, SUPERIOR) >> 8) & 0xFF);
    hyst_sup_dec = (get_memoria_temp(MEMORIA_HYST, SUPERIOR) & 0xFF);
    hyst_inf_ent = ((get_memoria_temp(MEMORIA_HYST, INFERIOR) >> 8) & 0xFF);
    hyst_inf_dec = (get_memoria_temp(MEMORIA_HYST, INFERIOR) & 0xFF);
    
    alrm_sup_ent = ((get_memoria_temp(MEMORIA_ALAR, SUPERIOR) >> 8) & 0xFF);
    alrm_sup_dec = (get_memoria_temp(MEMORIA_ALAR, SUPERIOR) & 0xFF);
    alrm_inf_ent = ((get_memoria_temp(MEMORIA_ALAR, INFERIOR) >> 8) & 0xFF);
    alrm_inf_dec = (get_memoria_temp(MEMORIA_ALAR, INFERIOR) & 0xFF);
  
  }
  
  ISR(USART_RX_vect)
  {
    int16_t dato;
    dato = mi_serial_read();
    if (dato == 'A')
    {
      CTMAX = 10;
    }

    if (dato == 'B')
    {
      CTMAX = 100;
    }
  }




/*********************************************************************************************************
 ****------FUNCIONES_FSERIE-----
*********************************************************************************************************/

  void mi_serial_begin(uint32_t velo)
  {

      switch (velo)
      {
      case 1200:

          UBRR0H = 0x03;
          UBRR0L = 0x40;
          UCSR0A = 0x0;
          break;

      case 2400:

          UBRR0H = 0x01;
          UBRR0L = 0xA0;
          UCSR0A = 0x0;
          break;

      case 4800:

          UBRR0H = 0x00;
          UBRR0L = 207;
          UCSR0A = 0x0;
          break;

      case 9600:

          UBRR0H = 0x00;
          UBRR0L = 103;
          UCSR0A = 0x0;
          break;

      case 19200:

          UBRR0H = 0x00;
          UBRR0L = 51;
          UCSR0A = 0x0;
          break;
      case 38400:

          UBRR0H = 0x00;
          UBRR0L = 25;
          UCSR0A = 0x0;
          break;

      case 57600:

          UBRR0H = 0x00;
          UBRR0L = 16;
          UCSR0A = 0x0;
          break;

      case 115200:

          UBRR0H = 0x00;
          UBRR0L = 0x08;
          UCSR0A = 0x0;
          break;

      case 200000:

          UBRR0H = 0x00;
          UBRR0L = 9;
          UCSR0A = 0x2;
          break;

      case 500000:

          UBRR0H = 0x00;
          UBRR0L = 3;
          UCSR0A = 0x2;
          break;

      case 1000000:

          UBRR0H = 0x00;
          UBRR0L = 1;
          UCSR0A = 0x2;
          break;
      };

      UCSR0B = (1 << RXEN0) | (1 << TXEN0);
      UCSR0C = (1 << UCSZ00) | (1 << UCSZ01);
  }

  void mi_serial_write(uint8_t ch)
  {
      uint8_t datoser;
      do
      {

          datoser = (UCSR0A & (1 << UDRE0));

      } while (datoser == 0);

      UDR0 = ch;
  }

  bool mi_serial_available()
  {
      if ((UCSR0A & (1 << RXC0)) != 0)
          return (true);
      else
          return (false);
  }

  uint8_t mi_serial_read()
  {

      return (UDR0);
  }

  int16_t mi_serial_read2()
  {
      if ((UCSR0A & (1 << RXC0)) != 0)
          return (UDR0);
      else
          return (256);
  }

  void mi_serial_write_str(char *pal)
  {
      int16_t ct;
      int16_t ctmax;
      ctmax = strlen(pal);
      ct = 0;

      for (ct = 0; ct < ctmax; ct++)
      {

          mi_serial_write_ch(pal[ct]);
        }
  }

    
    
    