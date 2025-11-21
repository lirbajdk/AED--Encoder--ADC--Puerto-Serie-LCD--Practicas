#ifndef MODOS_H
#define MODOS_H

#include "config.h"

void modos_init(void);
void modos_set(modos_set_t m);
modos_set_t modos_get(void);

void modos_flag_set(flag_modo_t f);
flag_modo_t modos_flag_get(void);

void modos_volver_menu_principal(void);
uint8_t modos_hay_que_volver(void);

#endif
