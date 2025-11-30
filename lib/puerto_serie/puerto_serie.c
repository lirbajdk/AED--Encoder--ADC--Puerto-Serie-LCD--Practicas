/*********************************************************************************************************
 ****------INCLUDES-----
*********************************************************************************************************/
  #include "timer.h"
  #include "ver_temperatura.h"
  #include "puerto_serie.h"
  #include "stdio.h"
  #include "stdlib.h"
  #include "memoria_temperatura.h"


/*********************************************************************************************************
 ****------DEFINES-----
*********************************************************************************************************/
  #define RX_BUF_SIZE 32

/*********************************************************************************************************
 ****------FUNCIONES-----
*********************************************************************************************************/
    // volatile int dato, datoih, datoil;
  /*****************************************************
   ****------TRANSMISOR-----
  *****************************************************/
    void transmisor_ps()
    {
      // Leer la temperatura en grados Celsius del primer sensor en el bus (índice 0)
      float tempC = (float)calcular_temperatura();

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
      
      unidad = (int8_t)get_unit_system();
    }

  /*****************************************************
   ****------RECEPTOR-----
  *****************************************************/
    volatile char rx_buf[RX_BUF_SIZE];
    volatile uint8_t rx_in = 0;
    volatile uint8_t rx_count = 0;

    int16_t rx_getchar(void)
    {
        static uint8_t rx_out = 0;
        int16_t c = -1;

        cli();
        if (rx_count > 0)
        {
            c = rx_buf[rx_out];
            rx_out = (rx_out + 1) % RX_BUF_SIZE;
            rx_count--;
        }
        sei();

        return c;
    }

    void recibir_comandos(void)
    {
        static char comando = 0;
        static char buffer[20];
        static uint8_t index = 0;

        int16_t d = rx_getchar(); // lee si hay algo
        if (d == -1) return; // nada para procesar

        char c = (char)d;

        // ======= 1) Todavía no tengo comando =======
        if (comando == 0)
        {
          if (c == '\n' || c == '\r') return;
          comando = c;     // ej "A"
          index = 0;
          return;
        }

        // ======= 2) Estoy leyendo números =======
        if (c == '\n' || c == '\r')
        {
          buffer[index] = '\0';
          uint16_t valor = atoi(buffer);   // << ENTERO DIRECTO
          procesar_comando(comando, valor);

          comando = 0;
          index = 0;
          return;
        }

        if ((c >= '0' && c <= '9') || c == '.' || c == '-')
        {
          if (index < sizeof(buffer)-1)
          {
              buffer[index++] = c;
          }
        }
    }

    void procesar_comando(char comando, uint16_t valor)
    {
      if (comando == 'A')
        CTMAX = 10;

      if (comando == 'B')
        CTMAX = 100;

      switch (comando)
      {
        case 'a':
        {
            set_memoria_temp(MEMORIA_HYST, SUPERIOR, valor);
        }  break;
      
        case 's':
        {
            set_memoria_temp(MEMORIA_HYST, INFERIOR, valor);
        }  break;

        case 'd':
        {
            set_memoria_temp(MEMORIA_ALAR, SUPERIOR, valor);
        }  break;
        case 'f':
        {
            set_memoria_temp(MEMORIA_ALAR, INFERIOR, valor);
        }  break;
        case 'g':
        {
            set_memoria_temp(MEMORIA_TEMP, ENTERO, valor/10);
            set_memoria_temp(MEMORIA_TEMP, DECIMAL_T, valor%10);
        }  break;

      }
    }


  /*****************************************************
   ****------INTERRUPCIÓN-----
  *****************************************************/
    ISR(USART_RX_vect)
    {
        char dato = UDR0;   // Leer UDR0 en ISR

        if (rx_count < RX_BUF_SIZE)   // espacio
        {
            rx_buf[rx_in] = dato;
            rx_in = (rx_in + 1) % RX_BUF_SIZE;
            rx_count++;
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
      do{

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

    
    
    