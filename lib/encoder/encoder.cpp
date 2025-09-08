#include <Arduino.h>
#include "ampu.h"
#include "dispa.h"
#include "timer.h"
#include "encoder.h"

// Variables globales
uint8_t encoder_count = 2;
volatile uint8_t boton_evento = 0;   // flag para indicar que hubo clic

//uint8_t enco_cnt_seg = 2;

// Interrupción por cambio en Puerto C (PCINT8-14)
ISR(PCINT1_vect)
{
    //static uint32_t last_button_time = 0;

    //uint8_t e_flg_bot = 0;   
    uint8_t current_state = read_encoder_pins();
    static uint8_t encoder_prev_state = 0;

    uint8_t state_change = (encoder_prev_state << 2) | current_state;
    uint8_t boton_presionado = (read_button() == 0);
    
    // Detectar transición
    if (current_state != encoder_prev_state && !boton_presionado)
    {
        // Máquina de estados para decodificar el encoder
        switch (state_change)
        {
        case 0b0001: // 00 -> 01: giro horario
        case 0b0111: // 01 -> 11: giro horario
        case 0b1110: // 11 -> 10: giro horario
        case 0b1000: // 10 -> 00: giro horario
            encoder_count = 1;
            //enco_cnt_seg == 1 ? enco_cnt_seg++ : enco_cnt_seg = 1;
            break;

        case 0b0010: // 00 -> 10: giro antihorario
        case 0b1011: // 10 -> 11: giro antihorario
        case 0b1101: // 11 -> 01: giro antihorario
        case 0b0100: // 01 -> 00: giro antihorario
            encoder_count = 0;
           //enco_cnt_seg == 0 ? enco_cnt_seg-- : enco_cnt_seg = 0;
            break;
        }
        encoder_prev_state = current_state;
    }

    // --- Detectar flanco del botón ---
    static uint8_t prev_btn = 1;
    if (prev_btn == 1 && boton_presionado == 0) {  
        boton_evento = 1;   // marcar evento
    }
    prev_btn = boton_presionado;
}

// Leer estado actual de los pines del encoder
uint8_t read_encoder_pins()
{
    return (PINC & (ENCODER_A_MASK | ENCODER_B_MASK)) >> ENCODER_A;
}

// Leer estado del botón
uint8_t read_button() {
    return (PINC & ENCODER_BTN_MASK); // 0 = presionado, 1 = no presionado
}

// Inicializar pines del encoder
void encoder_init(void) 
{
    // Configurar pines como entrada con pull-up
    DDRC &= ~(ENCODER_A_MASK | ENCODER_B_MASK | ENCODER_BTN_MASK);
    PORTC |= (ENCODER_A_MASK | ENCODER_B_MASK | ENCODER_BTN_MASK);
    
    // Leer estado inicial
    //encoder_prev_state = read_encoder_pins();
}

// Inicializar interrupciones PCINT para Puerto C
void pcint_init(void) 
{
    // Habilitar interrupciones para Puerto C (PCINT1)
    PCICR |= (1 << PCIE1);  // Habilitar PCINT para Puerto C
    
    // Configurar máscara para los pines específicos
    PCMSK1 |= (1 << PCINT9);   // PC0 (ENCODER_A)
    PCMSK1 |= (1 << PCINT10);   // PC1 (ENCODER_B)
    PCMSK1 |= (1 << PCINT11);  // PC2 (botón - opcional)
    
    // Habilitar interrupciones globales
    sei();
}

/*
void temporizador(){
    ///*--------------------------------------* /
    static uint16_t numero_seteado;  // si lo igualo a numero_g se frena en el ultimo numero 
    
    
    ///*--------------------------------------* /
    static uint8_t cnt = 0;  
    uint8_t remapeo = (uint16_t)(cnt * slc) / 255;  // si remapeo = (cnt * 15) / 255, es para mostrar en binario, si es de 0 
    ///*--------------------------------------* /
    // Leer valor actual de forma segura (deshabilitando interrupciones)
    cli();    
    uint8_t current_count = encoder_count;
    sei();
    /*-----------------------------------------* /
    /*-----------------------------------------* /
    /*-----------_SISTEMA-DE-CONTADOR_-----------* /
    switch (current_count) // mostrar en display valor varaido por el encoder
    {
    /*********************************** /
    case 0: // AUMENTO DE VALORES
    {
        cnt++;
        remapeo == slc ? remapeo = slc : remapeo; // con estas condiciones ternarias puedo hacer que cambia para qeu vaya literalmetne solo de 0 a 9 y de 9 a 0, o que vaya de 0 a 9 y vuelva a 0 o al reves
        encoder_count = 2;
    }
        break;
    /*********************************** /
    case 1: // DESAUMENTO DE VALORES
    {
        cnt--;
        remapeo == 1 ? remapeo = 1 : remapeo;  //limites para que no se zarpe del 0 a 99 o del 99 al 0, es goti 
        encoder_count = 2;
    }
        break;
    /*********************************** /
    case 2: // PARA MOSTRAR EN DISPLAYS
        multiplex(remapeo, DECIMAL);
        break; 
    /*********************************** /   
    }
    /*-----------_SISTEMA-DE-CONTADOR_-----------* /
    /*-------------------------------------------* /

            numero_seteado = numero_g;
        // tiempo hasat que el contador llegue a 0 y esto empieza a titilar durante 10 segundos antes de volver al estado de seteo
        static uint32_t time_0 = 0;
        if (numero_g == 0)
        {
            if (get_time() >= time_0 + 5000)//TIEMPO_FINAL)
            {
                //cual_bot = OFF;
                multiplex(2134,DECIMAL);
                //umero_g = numero_guardado;
            }
            multiplex(8888, DECIMAL);
        }
        else
        {
            time_0 = get_time();
            multiplex(numero_g);
            descontador_auto(); // con esto empieza a bajar a x velocidad, (me habia asustado pq lo empecé un dia y 3 dias depsues volví y estuve re fhashando buscando como bajaba)
            veinte_men();

            set_valor(PRENDIDO);
            
            // esta parte iria un if donde pregunte si se volvío a presionar el eje del encoedr así volver al numero seteado //if (accion_d_bo3 == APRETADO && est_ant_bot3 == SUELTO)
            // esta parte iria un if donde pregunte si se volvío a presionar el eje del encoedr así volver al numero seteado //{cual_bot = OFF; numero_g = numero_seteado;}
            // esta parte iria un if donde pregunte si se volvío a presionar el eje del encoedr así volver al numero seteado //est_ant_bot3 = accion_d_bo3;
        }

}

*/


static uint16_t numero_g = 0;

// Es para pasar de 1:00 a 0:59 y no 0:99
void veinte_men()
{
    if ((numero_g / 10) % 10 >= 6)
    {
        numero_g -= 100;
        numero_g += 60;
    }
}

// Es para pasar de 0:59 a 1:00 y no 0:60
void veinte_mas()
{
    if ((numero_g / 10) % 10 >= 6)
    {
        numero_g += 100;
        numero_g -= 60;
    }
}

// actualizo el valor del temporizador según el giro del encoder
void sistema_reloj(int8_t snt_g) // snt_g = sentido de giro
{
    if (snt_g > 0) // giro horario
    {
        if (numero_g < 5959) // limite max
        {
            numero_g++;
            veinte_mas(); // (0:59 -> 1:00 no 0:60)
        }
    }
    else if (snt_g < 0) // giro antihorario
    {
        if (numero_g > 0) // limite min
        {
            numero_g--;
            veinte_men(); // (1:00 -> 0:59 no 0:99)
        }
    }
}

// temporizador con encoder
void temporizador()
{
    /*--------------------------------------*/
    // Leer valor actual de forma segura (deshabilitando interrupciones)
    cli();
    uint8_t current_count = encoder_count;
    sei();
    /*--------------------------------------*/
    /*--------------------------------------*/
    switch (current_count)
    {
    case 0: // aumentar
        sistema_reloj(1);
        encoder_count = 2;
        break;
    case 1: // desaumentar
        sistema_reloj(-1);
        encoder_count = 2;
        break;
    case 2: // mostrar en display
        multiplex(numero_g, DECIMAL_P);
        break;
    }
}



void encoder(uint8_t m)
{
    // para indicar el valor del remapeo puede ser 9 o 99
    uint8_t slc = 0;
    uint8_t vec_fil = 0;
    switch (m)
    {
/************************ */
    case CONFIG_9:
        slc = 9;
        vec_fil = 0; 
        break;
/************************ */
    case CONFIG_99:
        slc = 99;
        vec_fil = 1;
        break;
/************************ */
    case CONFIG_CUENTA:
        
        break;
    }
    /*--------------------------------------*/
    /*--------------------------------------*/
    static uint8_t cnt = 0;  
    uint8_t remapeo = (uint16_t)(cnt * slc) / 255;  // si remapeo = (cnt * 15) / 255, es para mostrar en binario, si es de 0 
    /*--------------------------------------*/
    // Leer valor actual de forma segura (deshabilitando interrupciones)
    cli();    
    uint8_t current_count = encoder_count;
    sei();
    /*-----------------------------------------*/
    /*-----------------------------------------*/
    /*-----------_SISTEMA-DE-ELECCIÓN_para-9-y-99_-----------*/
    switch (current_count) // mostrar en display valor varaido por el encoder
    {
    /***********************************/
    case 0: // AUMENTO DE VALORES
    {
        cnt++;
        remapeo == slc ? remapeo = slc : remapeo; // con estas condiciones ternarias puedo hacer que cambia para qeu vaya literalmetne solo de 0 a 9 y de 9 a 0, o que vaya de 0 a 9 y vuelva a 0 o al reves
        encoder_count = 2;
    }
        break;
    /***********************************/
    case 1: // DESAUMENTO DE VALORES
    {
        cnt--;
        remapeo == 1 ? remapeo = 1 : remapeo;  //limites para que no se zarpe del 0 a 99 o del 99 al 0, es goti 
        encoder_count = 2;
    }
        break;
    /***********************************/
    case 2: // PARA MOSTRAR EN DISPLAYS
        multiplex(remapeo, DECIMAL);
        break; 
    /***********************************/   
    }
    /*-----------_SISTEMA-DE-ELECCIÓN_para-9-y-99_-----------*/
    /*-----------------------------------------*/
    /*------------GUARDA DE MEMORIA------------*/
    uint8_t enco_bot = read_button();   // 1 = presionado, 0 = suelto
    static uint8_t ea_enco_bot = 0;
    static uint32_t t_ant = 0;

    if (enco_bot && !ea_enco_bot) // flanco ascendente
    {
        if (get_time() >= t_ant)   // 50 ms de debounce
        {
            set_memoria(vec_fil, remapeo); // acción al clic
            t_ant = get_time() + DEBNCING;
        }
    }ea_enco_bot = enco_bot;
    /*------------GUARDA DE MEMORIA------------*/
    /*-----------------------------------------*/
}

/*-----------------------------------------*/
static uint8_t vec_mem[2][MAX_MEMORIA] = {
    {0,0,0,0,0,0},
    {0,0,0,0,0,0}
};
/*-----------------------------------------*/
// indices de columna para cada fila
static uint8_t ind_col[2] = {0,0};
/*-----------------------------------------*/
void set_memoria(uint8_t fila, uint8_t dto)
{
    if (ind_col[fila] < MAX_MEMORIA) {
        vec_mem[fila][ind_col[fila]] = dto;
        ind_col[fila]++;   // avanzo a la siguiente columna
    } else {
        // reinciar al llegar al maximo, si lo vacio puedo dejar que deje de aumentar el coso así se guardan los valores a largas distancias
        ind_col[fila] = 0;
        vec_mem[fila][ind_col[fila]] = dto;
    }
}
/*-----------------------------------------*/
// geter para la posición unica de la matriz
uint8_t get_memoria(uint8_t fila, uint8_t colum)
{
    return vec_mem[fila][colum];
}
/*-----------------------------------------*/
// Reinicio de fila
void reset_memoria(uint8_t fila)
{
    ind_col[fila] = 0;
    for (uint8_t i = 0; i < MAX_MEMORIA; i++)
        vec_mem[fila][i] = 0;
}
/*-----------------------------------------*/

