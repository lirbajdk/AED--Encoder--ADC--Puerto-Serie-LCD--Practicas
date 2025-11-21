#ifndef MEMORIA_H
#define MEMORIA_H

#include "config.h"

void memoria_init(void);

uint8_t memoria_get_temp_entero(void);
uint8_t memoria_get_temp_decimal(void);
uint8_t memoria_get_hyst_inf(void);
uint8_t memoria_get_hyst_sup(void);
uint8_t memoria_get_alar_inf(void);
uint8_t memoria_get_alar_sup(void);

void memoria_set_temp(uint8_t entero, uint8_t decimal);
void memoria_set_hyst_inf(uint8_t valor);
void memoria_set_hyst_sup(uint8_t valor);
void memoria_set_alar_inf(uint8_t valor);
void memoria_set_alar_sup(uint8_t valor);

float memoria_get_temp_deseada(void);
float memoria_get_hyst_inf_float(void);
float memoria_get_hyst_sup_float(void);
float memoria_get_alar_inf_float(void);
float memoria_get_alar_sup_float(void);

#endif
