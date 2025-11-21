#include "config.h"
#include "modos.h"
#include "menu_principal.h"
#include <avr/interrupt.h>

int main(void)
{
    // Inicializaciones (tu código de setup)
    modos_init();
    memoria_init();
    // LCD_init();
    // encoder_init();
    // etc.

    sei();  // Habilitar interrupciones

    while (1) {
        menu_principal();
    }

    return 0;
}
