#include "adquisidor.h"
#include "temperatura.h"
#include "memoria.h"
#include "modos.h"
#include "lcd.h"  // tu lib
#include "encoder.h"  // tu lib

static sensor_rtd_t pt100_estado = T_DESEADA_ACTIVATION;
static uint16_t est_ant_bot = 0;

void adquisidor_temperatura(void)
{
    uint16_t n_button = (uint16_t)((uint32_t)get_AD(0) * 500 / 1024);
    static uint32_t tiempo = 0;

    float pote = temperatura_calcular();
    float temp_set = memoria_get_temp_deseada();
    float hyst_inf = memoria_get_hyst_inf_float();
    float hyst_sup = memoria_get_hyst_sup_float();
    float alar_inf = memoria_get_alar_inf_float();
    float alar_sup = memoria_get_alar_sup_float();

    if (get_time() >= tiempo) {
        // Lógica de estados térmicos
        if (pote <= alar_inf) 
            pt100_estado = LOWER_LEVEL_ACTIVATION;
        else if (pote >= alar_sup)
            pt100_estado = UPPER_LEVEL_ACTIVATION;
        else 
            pt100_estado = T_DESEADA_ACTIVATION;

        switch (pt100_estado) {
            case LOWER_LEVEL_ACTIVATION:
                set_bit(PORTD, CALOVENTOR);
                set_bit(PORTD, VENTILADOR);
                set_bit(PORTC, ALARMA);
                break;

            case T_DESEADA_ACTIVATION:
                if (pote < hyst_inf) {
                    set_bit(PORTD, CALOVENTOR);
                    reset_bit(PORTD, VENTILADOR);
                    reset_bit(PORTC, ALARMA);
                } else if (pote < temp_set) {
                    set_bit(PORTD, CALOVENTOR);
                    reset_bit(PORTD, VENTILADOR);
                    reset_bit(PORTC, ALARMA);
                } else if (pote <= hyst_sup) {
                    reset_bit(PORTD, CALOVENTOR);
                    set_bit(PORTD, VENTILADOR);
                    reset_bit(PORTC, ALARMA);
                } else {
                    reset_bit(PORTD, CALOVENTOR);
                    set_bit(PORTD, VENTILADOR);
                    reset_bit(PORTC, ALARMA);
                }
                break;

            case UPPER_LEVEL_ACTIVATION:
                reset_bit(PORTD, CALOVENTOR);
                reset_bit(PORTD, VENTILADOR);
                set_bit(PORTC, ALARMA);
                break;
        }

        uint16_t est_ver = encoder_actualizar();
        static uint32_t tiempo_ver = 0;

        if (get_time() >= tiempo_ver) {
            switch (est_ver) {
                case VER1: case VER2:
                    {
                        char str1[20];
                        uint8_t temp_ent = (uint16_t)pote;
                        uint8_t temp_dec = ((uint16_t)(pote * 10)) % 10;
                        sprintf(str1, " T=%1d.%1dC       ", temp_ent, temp_dec);
                        LCD_SetCursor(1, 0);
                        LCD_Msg2LCD(str1);

                        char str2[20];
                        sprintf(str2, " Set=%d.%dC      ", memoria_get_temp_entero(), memoria_get_temp_decimal());
                        LCD_SetCursor(2, 0);
                        LCD_Msg2LCD(str2);
                    }
                    break;
                
                case VER3: case VER4:
                    {
                        char str3[20];
                        sprintf(str3, "HYST:%d/%d      ", memoria_get_hyst_inf(), memoria_get_hyst_sup());
                        LCD_SetCursor(1, 0);
                        LCD_Msg2LCD(str3);

                        char str4[20];
                        sprintf(str4, "ALARMAS:%d/%d      ", memoria_get_alar_inf(), memoria_get_alar_sup());
                        LCD_SetCursor(2, 0);
                        LCD_Msg2LCD(str4);
                    }
                    break;
            }
            tiempo_ver = get_time() + MUXomg;
        }

        tiempo = get_time() + MUXomg;
    }

    if (n_button != APRETADO && est_ant_bot != APRETADO) {
        if (n_button != APRETADO && BOTON_4) modos_volver_menu_principal();
    }
    est_ant_bot = n_button;
}
