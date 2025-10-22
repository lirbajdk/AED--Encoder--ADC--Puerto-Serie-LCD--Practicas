
#include "timer.h"
#include "adc.h"
#include "atum.h"





uint16_t descontador_auto_c(uint16_t numero_g)
{ /*tiempo copia del tiempo que crea el desconteo*/
    static uint32_t time_stamp = 0;

    if (get_time() > time_stamp)
    {
        time_stamp = get_time() + SPEED_DES;
        numero_g--;
    }
    return numero_g;
}



uint16_t subidor_c(uint16_t numero_g)
{ /*tiempo copia del tiempo para el botón que sube*/
    static uint32_t time_stamp = 0;

    // veinte_mas(numero_g);
    if (get_time() > time_stamp)
    {
        time_stamp = get_time() + SPEED_UP;
        numero_g++;
    }
    return numero_g;
}



uint16_t bajador_c(uint16_t numero_g)
{ /*tiempo copia del tiempo para el botón que baja*/
    static uint32_t time_stamp = 0;

    // veinte_men(numero_g);
    if (get_time() > time_stamp)
    {
        time_stamp = get_time() + SPEED_DOWN;
        numero_g--;
    }    
    return numero_g;
}


/////////////////////////
/*Es para pasar de 1:00 a 0:59 y no 0:99*/
uint16_t veinte_men_c(uint16_t numero_g)
{
    if ((numero_g / 10) % 10 >= 6)
    {
        numero_g -= 100;
        numero_g += 60;
    }
    return numero_g;
}


/*Es para pasar de 0:59 a 1:00 y no 0:60*/
uint16_t veinte_mas_c(uint16_t numero_g)
{
    if ((numero_g / 10) % 10 >= 6)
    {
        numero_g += 100;
        numero_g -= 60;
    }
    return numero_g;
}