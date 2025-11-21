#include "memoria.h"

static uint8_t memoria_set[3][4] = {
    {28, 1,  0,  0},   // Temp deseada 28.1°C
    {24,  0, 32,  0},  // Hysteresis inf 24.0 – sup 32.0
    {26,  0, 30,  0}   // Alarmas inf 26.0 – sup 30.0
};

void memoria_init(void) { /* Cargar desde EEPROM si es necesario */ }

uint8_t memoria_get_temp_entero(void) { return memoria_set[MEMORIA_TEMP][ENTERO]; }
uint8_t memoria_get_temp_decimal(void) { return memoria_set[MEMORIA_TEMP][DECIMAL_T]; }
uint8_t memoria_get_hyst_inf(void)     { return memoria_set[MEMORIA_HYST][INFERIOR]; }
uint8_t memoria_get_hyst_sup(void)     { return memoria_set[MEMORIA_HYST][SUPERIOR]; }
uint8_t memoria_get_alar_inf(void)     { return memoria_set[MEMORIA_ALAR][INFERIOR]; }
uint8_t memoria_get_alar_sup(void)     { return memoria_set[MEMORIA_ALAR][SUPERIOR]; }

void memoria_set_temp(uint8_t entero, uint8_t decimal) {
    memoria_set[MEMORIA_TEMP][ENTERO]    = entero;
    memoria_set[MEMORIA_TEMP][DECIMAL_T] = decimal;
}
void memoria_set_hyst_inf(uint8_t v) { memoria_set[MEMORIA_HYST][INFERIOR] = v; }
void memoria_set_hyst_sup(uint8_t v) { memoria_set[MEMORIA_HYST][SUPERIOR] = v; }
void memoria_set_alar_inf(uint8_t v) { memoria_set[MEMORIA_ALAR][INFERIOR] = v; }
void memoria_set_alar_sup(uint8_t v) { memoria_set[MEMORIA_ALAR][SUPERIOR] = v; }

float memoria_get_temp_deseada(void) {
    return memoria_get_temp_entero() + memoria_get_temp_decimal() / 10.0f;
}
float memoria_get_hyst_inf_float(void) { return memoria_get_hyst_inf() / 10.0f; }
float memoria_get_hyst_sup_float(void) { return memoria_get_hyst_sup() / 10.0f; }
float memoria_get_alar_inf_float(void) { return memoria_get_alar_inf() / 10.0f; }
float memoria_get_alar_sup_float(void) { return memoria_get_alar_sup() / 10.0f; }
