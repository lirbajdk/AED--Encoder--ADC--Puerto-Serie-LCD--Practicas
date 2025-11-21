#include "menu_principal.h"
#include "modos.h"
#include "adquisidor.h"
#include "seteo_temp.h"
#include "encoder.h"
#include "lcd.h"

void menu_principal(void)
{
    static uint8_t set_ = 0;
    static uint8_t enco_bot_ant = 0;
    uint8_t enco_bot = estado_botn();
    
    uint8_t current_count = get_ENCODER();

    if (set_ != SETEADO) {
        LCD_Clrscr();
        switch (current_count) {
            case CARGA:
                LCD_SetCursor(1, 0);
                LCD_Msg2LCD("GIRE EL ENCODER ");
                LCD_SetCursor(2, 0);
                LCD_Msg2LCD("PARA EMPEZAR    ");
                break;
            case MODO_MEDICION:
                LCD_SetCursor(1, 0);
                LCD_Msg2LCD("VER MEDICION <-- ");
                LCD_SetCursor(2, 0);
                LCD_Msg2LCD("CONFIGURAR       ");
                if (enco_bot == APRETADO && enco_bot_ant == SUELTO) {
                    modos_flag_set(F_MIDIENDO);
                    set_ = SETEADO;
                }
                break;
            case MODO_CONFIGURAR:
                LCD_SetCursor(1, 0);
                LCD_Msg2LCD("VER MEDICION     ");
                LCD_SetCursor(2, 0);
                LCD_Msg2LCD("CONFIGURAR <-- ");
                if (enco_bot == APRETADO && enco_bot_ant == SUELTO) {
                    modos_flag_set(F_CONFIGURANDO);
                    set_ = SETEADO;
                }
                break;
        }
    }

    switch (modos_flag_get()) {
        case F_MIDIENDO:
            adquisidor_temperatura();
            break;
        case F_CONFIGURANDO:
            seteo_temp();
            break;
        default:
            break;
    }

    if (modos_hay_que_volver()) {
        set_ = RESET;
        modos_flag_set(F_SIN_ELECCION);
    }

    enco_bot_ant = enco_bot;
    select_ADC_ch(0);
}
