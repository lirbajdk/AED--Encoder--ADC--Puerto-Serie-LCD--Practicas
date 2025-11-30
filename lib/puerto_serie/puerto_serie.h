#ifndef PUERTO_SERIE_H
#define PUERTO_SERIE_H

#ifdef __cplusplus
extern "C"
{
#endif
/*********************************************************************************************************
 *** INCLUDES GLOBALES
*********************************************************************************************************/

    #include <Arduino.h>
    #include "ampu.h"
    #include "atum.h"
    #include <string.h>
    #include "avr/io.h"

/*********************************************************************************************************
 *** DEFINES
**********************************************************************************************************/

    #define initserie mi_serial_begin
    #define seriereadch mi_serial_read
    #define mi_serial_write_ch mi_serial_write
    #define serieavailable mi_serial_available
    #define seriereadch2 mi_serial_read2

/*****************************************************
    TIEMPOS DE ESPERA
*****************************************************/

/*********************************************************************************************************
    PROTOTIPOS DE FUNCIONES GLOBALES
**********************************************************************************************************/
/*****************************************************
    FUNCIONES CONTROL
*****************************************************/
    void transmisor_ps();

/*****************************************************
    FUNCIONES FSERIE
*****************************************************/
    void mi_serial_begin(uint32_t velo);
    void mi_serial_write(uint8_t ch);
    bool mi_serial_available();
    uint8_t mi_serial_read();
    int16_t mi_serial_read2();
    void mi_serial_write_str(char *pal);

    int16_t rx_getchar(void);
    void recibir_comandos(void);
    void procesar_comando(char comando, uint16_t valor);


    /*********************************************************************************************************
        GLUT
    *********************************************************************************************************/
        volatile int16_t cmr1,mcr1,ctinc,CTMAX;
        volatile int16_t datoih,datoil;

        volatile uint16_t hyst_sup_ent, hyst_sup_dec, hyst_inf_ent, hyst_inf_dec;
        volatile uint16_t alrm_sup_ent, alrm_sup_dec, alrm_inf_ent, alrm_inf_dec;
        volatile uint16_t set_temp_enth, set_temp_entl, set_temp_dech, set_temp_decl;
        volatile uint8_t unidad;
    /*********************************************************************************************************
        PROTOTIPOS DE ESTRUCTURAS/ENUM
    **********************************************************************************************************/

#ifdef __cplusplus
}
#endif

#endif
