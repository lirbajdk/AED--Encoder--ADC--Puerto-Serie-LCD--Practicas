
/*********************************************************************************************************
 ****------INCLUDES-----
*********************************************************************************************************/
    #include "memoria_temperatura.h"
    #include "ampu.h"
    #include "dispa.h"
    #include "timer.h"
    #include "adc.h"
    #include "encoder.h"
    #include "driver_lcd.h"
    #include "manjo_lcd.h"
    #include "stdio.h"
    #include "stdlib.h"
    #include <util/delay.h>
    #include "atum.h"
    #include "promm.h"

/*********************************************************************************************************
 ****------DEFINES-----
*********************************************************************************************************/
    /*****************************************************
        SISTMEA DE UNIDAD
    *****************************************************/
        #define FAHR 1 
        #define CELS 0

/*****************************************************************************************************
 ****------MEMORIA-----
*****************************************************************************************************/ 
        /***************************************************
            SISTEMA DE MEMORIA (inicialmente con un default)
        ***************************************************/
            static uint16_t memoria_set[3][4] =
            {                    
                {28, 1, 0 , 0}, //~ TEMPWERATURA
                {265, 305, 0, 0}, //~ HYSTERESIS
                {244, 328, 0 ,0}  //~ ALARMAS
            };


        /***************************************************
            SISTEMA DE MEMORIA (inicialmente con un default)
        ***************************************************/
            uint16_t get_memoria_temp(uint16_t fila, uint16_t columna)
            {                    
                return memoria_set[fila][columna]; 
            }

            void set_memoria_temp(uint8_t fila, uint8_t columna, uint16_t new_val)
            {                    
                memoria_set[fila][columna] = new_val;
            }

    /***************************************************************
        SISTEMA DE UNIDAD
    ***************************************************************/
        void conversor_cels_fahr(uint16_t tempC, uint8_t fila, uint8_t columna)
        {
            set_memoria_temp(fila, columna, 0);

            uint32_t tempF = (tempC * 9) / 5 + 320;
            set_memoria_temp(fila, columna, tempF);
        }

        void conversor_fahr_cels(uint16_t tempF, uint8_t fila, uint8_t columna)
        {
            set_memoria_temp(fila, columna, 0);

            uint32_t tempC = ((tempF - 320) * 5) / 9;
            set_memoria_temp(fila, columna, tempC);
        }

        /***************************************************************
            SISTEMA DE UNIDAD (especifico temperatura)
        ***************************************************************/
            void conversor_cels_fahr_temp(uint16_t tempC)
            {
                uint32_t tempF = (tempC * 9) / 5 + 320;

                    uint16_t temp_ent = tempF/10;      // parte entera
                    uint16_t temp_dec = tempF % 10;     // parte decimal

                set_memoria_temp(MEMORIA_TEMP, ENTERO, temp_ent);
                set_memoria_temp(MEMORIA_TEMP, DECIMAL_T, temp_dec);

                //set_memoria_temp(fila, columna, tempC);
            }

            void conversor_fahr_cels_temp(uint16_t tempF)
            {
                uint32_t tempC = ((tempF - 320) * 5) / 9;

                    uint16_t temp_ent = tempC/10;      // parte entera
                    uint16_t temp_dec = tempC % 10;     // parte decimal

                set_memoria_temp(MEMORIA_TEMP, ENTERO, temp_ent);
                set_memoria_temp(MEMORIA_TEMP, DECIMAL_T, temp_dec);

                //set_memoria_temp(fila, columna, tempC);
            }


        static unit_t unidad_temp = CELSIUS;


            unit_t get_unit_system()
            {                    
                return unidad_temp; 
            }

            void set_unit_system(unit_t new_val)
            {                    
                unidad_temp = new_val;
            }


        void unit_system()
        {
            static uint8_t est_ant_unidad = CELS;

            switch (unidad_temp)
            {
                case CELSIUS:
                {
                    if(est_ant_unidad == FAHR)
                    {
                        //! TEMPERATURA SET -----------------------------------------
                        conversor_fahr_cels_temp(get_memoria_temp(MEMORIA_TEMP, ENTERO)*10 + (get_memoria_temp(MEMORIA_TEMP, DECIMAL_T)));
                        //! ---------------------------------------------------------
                        //! NIVELES DE HYSTERESIS -----------------------------------
                        conversor_fahr_cels(get_memoria_temp(MEMORIA_HYST, INFERIOR),
                                                    MEMORIA_HYST, INFERIOR);

                        conversor_fahr_cels(get_memoria_temp(MEMORIA_HYST, SUPERIOR),
                                                    MEMORIA_HYST, SUPERIOR);
                        //! ---------------------------------------------------------
                        //! NIVELES DE ALARAM ---------------------------------------
                        conversor_fahr_cels(get_memoria_temp(MEMORIA_ALAR, INFERIOR),
                                                    MEMORIA_ALAR, INFERIOR);                                                

                        conversor_fahr_cels(get_memoria_temp(MEMORIA_ALAR, SUPERIOR),
                                                    MEMORIA_ALAR, SUPERIOR);
                        //! ---------------------------------------------------------

                    }// else return;
                }   break;
                
                case FAHRANHEIT:
                {
                    //! TEMPERATURA SET -----------------------------------------
                    conversor_cels_fahr_temp(get_memoria_temp(MEMORIA_TEMP, ENTERO)*10 + (get_memoria_temp(MEMORIA_TEMP, DECIMAL_T)));

                    //! ---------------------------------------------------------
                    //! NIVELES DE HYSTERESIS -----------------------------------
                    conversor_cels_fahr(get_memoria_temp(MEMORIA_HYST, INFERIOR),
                                                MEMORIA_HYST, INFERIOR);

                    conversor_cels_fahr(get_memoria_temp(MEMORIA_HYST, SUPERIOR),
                                                MEMORIA_HYST, SUPERIOR);
                    //! ---------------------------------------------------------
                    //! NIVELES DE ALARAM ---------------------------------------
                    conversor_cels_fahr(get_memoria_temp(MEMORIA_ALAR, INFERIOR),
                                                MEMORIA_ALAR, INFERIOR);                                                

                    conversor_cels_fahr(get_memoria_temp(MEMORIA_ALAR, SUPERIOR),
                                                MEMORIA_ALAR, SUPERIOR);
                    //! ---------------------------------------------------------

                        est_ant_unidad = FAHR;
                }   break;
            }
            
        }
















