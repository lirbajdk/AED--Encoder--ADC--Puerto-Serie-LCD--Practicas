#include "dispa.h"
#include "timer.h"
#include "ampu.h"

// PD4 sector de arriba

// MULTIPLEXADO PARA EL VALOR DE TENSIÓN
void fundis(uint8_t num_dis_final) // función doisplay
{
  static uint16_t dispa[14] =
      {
          /*dcbapgfe*/
          0b11110011, // 0: enciende a, b, c, d, e, f
          0b01100000, // 1: enciende b, c
          0b10110101, // 2: enciende a, b, d, e, g
          0b11110100, // 3: enciende a, b, c, d, g
          0b01100110, // 4: enciende b, c, f, g
          0b11010110, // 5: enciende a, c, d, f, g
          0b11011111, // 6: enciende a, c, d, e, f, g
          0b01110000, // 7: enciende a, b, c
          0b11111111, // 8: enciende a, b, c, d, e, f, g
          0b11110110, // 9: enciende a, b, c, d, f, g

          0b00000000, // VALORES PARA EL BINARIO_1
          0b01000000, // VALORES PARA EL BINARIO_1
          0b00000001, // VALORES PARA EL BINARIO_1
          0b01000001  // VALORES PARA EL BINARIO_1

      };

  PORTD = (PORTD & 0b00001111) | ((~dispa[num_dis_final] & 0b11110000)); // enmascarar para PORTD: PD4 a PB3
  PORTB = (PORTB & 0b11110000) | ((~dispa[num_dis_final] & 0b00001111)); // enmascarar para PORTB: solo PB0      // por este punto lo que vy a ahcer es desabilitar el apagado de todos los segmentos voy a dejar los de arriba a libertad
}

uint8_t parpadeo()
{
  static uint32_t time_88 = 0;
  static uint8_t flag_88 = 0;

  if (get_time() >= time_88 + PARPADEO)
  {
    time_88 = get_time();
    flag_88 = !flag_88;
  }
  return flag_88;
}
void apagado()
{
  PORTD &= ~((1 << PD2) | (1 << PD3));
  PORTB &= ~((1 << PB4) | (1 << PB5));
}
void prendido()
{
  PORTD |= ((1 << PD2) | (1 << PD3));
  PORTB |= ((1 << PB4) | (1 << PB5));
}
void muestreo(uint8_t num_dis_final, uint16_t dispa[])
{
  PORTD = (PORTD & 0b00001111) | ((~dispa[num_dis_final] & 0b11110000)); // enmascarar para PORTD: PD4 a PB3
  PORTB = (PORTB & 0b11110000) | ((~dispa[num_dis_final] & 0b00001111)); // enmascarar para PORTB: solo PB0      // por este punto lo que vy a ahcer es desabilitar el apagado de todos los segmentos voy a dejar los de arriba a libertad
}

/////////////////////////////////////////////////
// ACTIVACIÓN DEL DISPLAY Y ENVIADOR DE DATOS PARA EL MUESTREO
void multiplex(uint16_t num_dis, uint8_t modo)
{
  static uint32_t vartime = 0; // conjunto con el gater del tiempo para crear un bien muestreo
  static uint8_t punto = 0;

  uint8_t flanco = parpadeo();

  static uint8_t fla = 0;

  uint16_t dispa_1 = 0; // dato a mandar en el multiplexado
  uint16_t dispa_2 = 0; // dato a mandar en el multiplexado
  uint16_t dispa_3 = 0; // dato a mandar en el multiplexado
  uint16_t dispa_4 = 0; // dato a mandar en el multiplexado

  static uint8_t cnt_dispa = 0;

  switch (modo)
  {
  case DECIMAL: // Conversor del Decimal
    dispa_1 = (num_dis / 1000) % 10;
    dispa_2 = (num_dis / 100) % 10;
    dispa_3 = (num_dis / 10) % 10;
    dispa_4 = num_dis % 10;
    punto = 0;

    break;

  case DECIMAL_P: // Conversor del Decimal
    dispa_1 = (num_dis / 1000) % 10;
    dispa_2 = (num_dis / 100) % 10;
    dispa_3 = (num_dis / 10) % 10;
    dispa_4 = num_dis % 10;
    punto = 1;
    break;

  case BINARIO_1: // Conversor del Binario
    dispa_1 = 10 + ((num_dis));
    dispa_2 = 10 + ((num_dis));
    dispa_3 = 10 + ((num_dis));
    dispa_4 = 10 + ((num_dis));

    break;
  }

  if (get_time() > vartime)
  {
    // delay n bloqueante
    if (num_dis == 8888 && flanco == 0)
    {
      PORTD &= ~((1 << PD2) | (1 << PD3));
      PORTB &= ~((1 << PB4) | (1 << PB5));
      clear_bit(PORTB, PB1);

      PORTD &= 0b00001111; // apaga s
      PORTB &= 0b11110000; // apaga PB0
    }
    else
    {
      apagado();
      // set_bit(PORTB, PB3); // punto

      switch (cnt_dispa)
      {
        // ************************************************************* /
      case 0:
        PORTD |= (1 << PD2);
        fundis(dispa_1); // miles

        set_bit(PORTB, PB3);

        fla = 0;
        break;
        //************************************************************* /
      case 1:
        PORTD |= (1 << PD3);
        fundis(dispa_2); // centena

        if (punto == 1)
          clear_bit(PORTB, PB3);
        else
          set_bit(PORTB, PB3); // punto
        break;
        //************************************************************* /
      case 2:
        PORTB |= (1 << PB4);
        fundis(dispa_3); // decena

        set_bit(PORTB, PB3);

        break;
        //************************************************************* /
      case 3:
        PORTB |= (1 << PB5);
        fundis(dispa_4); // unidad

        set_bit(PORTB, PB3);

        fla = 1;
        break;
        //************************************************************* /
      }

      if (cnt_dispa <= 3 && fla == 0)
        cnt_dispa++;
      if (cnt_dispa >= 0 && fla == 1)
        cnt_dispa--;

      vartime = get_time() + T_MUX;
    }
  }
}
/////////////////////////////////////////////////
/////////////////////////////////////////////////
/*void destiempo()
{ver si usar esto para la cosa del estela, fijate que vas a tener que crear otra función de apagado que
funcione diferente y le ponga una retencitencion o activación fantasma
          //apagado();
        if(ti_muxe == T_MUX_L)
          fundis(dispa_4); // unidad


        //apagado();
        if(ti_muxe == T_MUX_L)
          fundis(dispa_3); // decena


        //apagado();
        if(ti_muxe == T_MUX_L)
          fundis(dispa_2); // centena


          //apagado();
        if(ti_muxe == T_MUX_L)
          fundis(dispa_1); // unidad de mil
}*/

/*
0b00010000, // segmento a
0b00100000, // segmento b
0b01000000, // segmento c
0b10000000, // segmento d
0b00000001, // segmento e
0b00000010, // segmento f
0b00000100, // segmento g
0b00001000, // segmento x
*/

void fundis_secuen(uint8_t num_dis_final) // función doisplay
{
  static uint8_t dispa[24] =
      {
          /////////////////////////////////////////////////////
          /*dcbapgfe*/
          0b00001000, // segmento x
          0b00000010, // segmento f
          0b00010000, // segmento a x4
          0b00100000, // segmento b
          /*dcbapgfe*/
          0b00001000, // segmento x espacio
          0b00001000, // segmento x espacio
          0b00001000, // segmento x espacio
          0b00001000, // segmento x espacio
                      /////////////////////////////////////////////////////
          /*dcbapgfe*/
          0b00001000, // segmento x
          0b00000001, // segmento e
          0b10000000, // segmento d x4
          0b01000000, // segmento c
          /*dcbapgfe*/
          0b00001000, // segmento x espacio
          0b00001000, // segmento x espacio
          0b00001000, // segmento x espacio
          0b00001000, // segmento x espacio

          0b10010011, // VALORES PARA EL BINARIO_2

          0b10000000, // MEDIO BAJO
          0b10000000, // EXTREMO IZQUIERZA
          0b10000000, // EXTREMO DERECHO
          0b00000000, // VALORES PARA EL BINARIO_2          0b10010011, // VALORES PARA EL BINARIO_2

          0b11110000, // VALORES PARA EL BINARIO_2
          0b10010011  // VALORES PARA EL BINARIO_2
      };

  PORTD = (PORTD & 0b00001111) | ((~dispa[num_dis_final] & 0b11110000)); // enmascarar para PORTD: PD4 a PB3
  PORTB = (PORTB & 0b11110000) | ((~dispa[num_dis_final] & 0b00001111)); // enmascarar para PORTB: solo PB0      // por este punto lo que vy a ahcer es desabilitar el apagado de todos los segmentos voy a dejar los de arriba a libertad
}

void multiplex_secuen(uint32_t dato, uint8_t n_sec, uint16_t vel)
{
  static uint32_t vartime = 0; // conjunto con el gater del tiempo para crear un bien muestreo
  static uint8_t punto = 0;

  // static uint32_t tiemulti = 0;

  uint8_t flanco = parpadeo();

  static uint8_t fla = 0;
  static uint8_t fla_ant = 1;
  static uint8_t secuencia = 1;

  static uint8_t secuencia2 = 1;

  uint8_t dispa_1 = 0; // dato a mandar en el multiplexado
  uint8_t dispa_1_1 = 0;
  // uint16_t dispa_1_2 = 0;
  uint8_t dispa_2 = 0; // dato a mandar en el multiplexado
                       // uint16_t dispa_2_1 = 0;
                       // uint16_t dispa_2_2 = 0;
  uint8_t dispa_3 = 0; // dato a mandar en el multiplexado
                       // uint16_t dispa_3_1 = 0;
                       // uint16_t dispa_3_2 = 0;
  uint8_t dispa_4 = 0; // dato a mandar en el multiplexado
  uint8_t dispa_4_1 = 0;
  static uint8_t dispa_ant = 0;
  // uint16_t dispa_4_2 = 0;

  uint8_t dispa_ant = 0;

  static uint8_t cnt_dispa = 0;

  switch (n_sec)
  {
  case SEC_0: // Conversor del Decimal
  {
    dispa_1 = (dato / 1000) % 10;
    dispa_2 = (dato / 100) % 10;
    dispa_3 = (dato / 10) % 10;
    dispa_4 = dato % 10;
    punto = 0;
  }
  break;

  case SEC_2: // Conversor del Decimal
  {
    dispa_1 = (dato / 1000) % 10;
    dispa_2 = (dato / 100) % 10;
    dispa_3 = (dato / 10) % 10;
    dispa_4 = dato % 10;
    punto = 1;
  }
  break;

  case SEC_3: // Conversor del Binario
  {
    if (fla == 0 && fla_ant == 1)
    {
      cnt_dispa = 0;
      secuencia2 = 0;
    }
    else if (fla == 1 && fla_ant == 0)
    {
      cnt_dispa = 5;
      secuencia2 = 1;
    }

    if (secuencia2 == 0)
    {

      dispa_1_1 = 4 + (dato / 100000) % 10;
      dispa_1 = 4 + (dato / 10000) % 10;
      dispa_2 = 4 + (dato / 1000) % 10;
      dispa_3 = 4 + (dato / 100) % 10;
      dispa_4 = 4 + (dato / 10) % 10;
      dispa_4_1 = 4 + dato % 10;
    }
    else if (secuencia2 == 1)
    {
      dispa_1_1 = 12 + (dato / 100000) % 10;
      dispa_1 = 12 + (dato / 10000) % 10;
      dispa_2 = 12 + (dato / 1000) % 10;
      dispa_3 = 12 + (dato / 100) % 10;
      dispa_4 = 12 + (dato / 10) % 10;
      dispa_4_1 = 12 + dato % 10;
    }
  }
  break;

  case SEC_4: // Conversor del Binario
    if (fla == 0 && fla_ant == 1)
    {
      cnt_dispa = 0;
      secuencia = 0;
    }
    else if (fla == 1 && fla_ant == 0)
    {
      cnt_dispa = 5;
      secuencia = 1;
    }

    if (secuencia == 0)
    {

      dispa_1_1 = (dato / 100000) % 10;
      dispa_1 = (dato / 10000) % 10;
      dispa_2 = (dato / 1000) % 10;
      dispa_3 = (dato / 100) % 10;
      dispa_4 = (dato / 10) % 10;
      dispa_4_1 = dato % 10;
    }
    else if (secuencia == 1)
    {
      dispa_1_1 = 8 + (dato / 100000) % 10;
      dispa_1 = 8 + (dato / 10000) % 10;
      dispa_2 = 8 + (dato / 1000) % 10;
      dispa_3 = 8 + (dato / 100) % 10;
      dispa_4 = 8 + (dato / 10) % 10;
      dispa_4_1 = 8 + dato % 10;
    }

    break;
  }

  if (get_time() > vartime)
  {
    // delay n bloqueante
    if (dato == 8888 && flanco == 0)
    {

      PORTD &= ~((1 << PD2) | (1 << PD3));
      PORTB &= ~((1 << PB4) | (1 << PB5));
      clear_bit(PORTB, PB1);

      PORTD &= 0b00001111; // apaga s
      PORTB &= 0b11110000; // apaga PB0
    }
    else
    {

      apagado();
      switch (cnt_dispa)
      {
        // ************************************************************* /
      case 0:
        PORTD |= (1 << PD2);
        fundis_secuen(dispa_1_1); // miles
        dispa_ant = dispa_1_1;

        set_bit(PORTB, PB3);

        fla_ant = fla;
        fla = 0;
        break;
        //************************************************************* /
      case 1:
        PORTD |= (1 << PD2);

        fundis_secuen(dispa_1); // centena
        dispa_ant = dispa_1;

        if (punto == 1)
          clear_bit(PORTB, PB3);
        else
          set_bit(PORTB, PB3); // punto
        break;
        //************************************************************* /
      case 2:
        PORTD |= (1 << PD3);

        fundis_secuen(dispa_2); // centena
        dispa_ant = dispa_2;

        if (punto == 1)
          clear_bit(PORTB, PB3);
        else
          set_bit(PORTB, PB3); // punto
        break;
        //************************************************************* /
      case 3:
        PORTB |= (1 << PB4);

        fundis_secuen(dispa_3); // decena
        dispa_ant = dispa_3;

        set_bit(PORTB, PB3);

        break;
        //************************************************************* /
      case 4:
        PORTB |= (1 << PB5);

        fundis_secuen(dispa_4); // unidad
        //-------------------------------
        // PORTD |= (1 << PD2);
        // fundis_secuen(dispa_1); // unidad de mil

        set_bit(PORTB, PB3);

        break;
        //************************************************************* /
      case 5:
        PORTB |= (1 << PB5);
        fundis_secuen(dispa_4_1); // unidad
        dispa_ant = dispa_4_1;

        set_bit(PORTB, PB3);

        fla_ant = fla;
        fla = 1;
        break;
        //************************************************************* /
      }

      if (cnt_dispa <= 5 && fla == 0)
        cnt_dispa++;

      if (cnt_dispa >= 0 && fla == 1)
        cnt_dispa--;

      vartime = get_time() + vel; // T_MUX_LAR; // vel;
    }
  }
}

/*
void estela(uint8_t cnt_dispa, uint8_t dispa_ant)
{
      switch (cnt_dispa)
      {
        // ************************************************************* /
      case 0:
        PORTD |= (1 << PD2);
        fundis_secuen(dispa_ant); // miles


        set_bit(PORTB, PB3);
        fla_ant = fla;
        fla = 0;
        break;
        //************************************************************* /
      case 1:
        PORTD |= (1 << PD2);
        fundis_secuen(dispa_1); // centena


        if (punto == 1) clear_bit(PORTB, PB3);
        else            set_bit(PORTB, PB3); // punto
        break;
        //************************************************************* /
      case 2:
        PORTD |= (1 << PD3);
        fundis_secuen(dispa_2); // centena


        if (punto == 1) clear_bit(PORTB, PB3);
        else            set_bit(PORTB, PB3); // punto
        break;
        //************************************************************* /
      case 3:
        PORTB |= (1 << PB4);
        fundis_secuen(dispa_3); // decena


        set_bit(PORTB, PB3);
        break;
        //************************************************************* /
      case 4:
        PORTB |= (1 << PB5);
        fundis_secuen(dispa_4); // unidad

        set_bit(PORTB, PB3);
        break;
        //************************************************************* /
      case 5:
        PORTB |= (1 << PB5);
        fundis_secuen(dispa_4_1); // unidad

        set_bit(PORTB, PB3);
        fla_ant = fla;
        fla = 1;
        break;
        //************************************************************* /
      }

      if (cnt_dispa <= 5 && fla == 0)
      {
        cnt_dispa++;
      }
      if (cnt_dispa >= 0 && fla == 1)
      {
        cnt_dispa--;
      }
}*/