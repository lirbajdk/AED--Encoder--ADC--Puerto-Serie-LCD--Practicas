#include "modos.h"

static modos_set_t modo_actual = ESPERA_ORDEN;
static flag_modo_t flag_modo = F_SIN_ELECCION;
static uint8_t flg_back = 0;

void modos_init(void) {
    modo_actual = ESPERA_ORDEN;
    flag_modo = F_SIN_ELECCION;
    flg_back = 0;
}

void modos_set(modos_set_t m) { modo_actual = m; }
modos_set_t modos_get(void)   { return modo_actual; }

void modos_flag_set(flag_modo_t f) { flag_modo = f; }
flag_modo_t modos_flag_get(void)   { return flag_modo; }

void modos_volver_menu_principal(void) { flg_back = 1; }
uint8_t modos_hay_que_volver(void) {
    uint8_t tmp = flg_back;
    flg_back = 0;
    return tmp;
}
