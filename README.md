
# titulo
## subtitulo
### subsubtitulo

# Trabajo práctico N°4 Practica con LCD. Código disponible en moodle, sobre SimulIDE

1- Probar diferentes comandos LCD: borrado, desplazamiento, etc
2- Crear caracteres personalizados
3- Probar los ejemplos en el Nano + LCD (entrenador)
4- Mostrar un valor del ADC directo en el LCD
5- Mostrar un valor del ADC (en volts) en el LCD
6- Mostrar la cuenta del encoder en el LCD
7- Crear distintas cadenas que puedan ser invocadas mediante vector + puntero. Cree funciones para el manejo de caracteres y cadenas





digitalRead(pin)        -->> (PINx & (1 << bit)) ? HIGH : LOW

digitalWrite(pin, HIGH) -->> PORTx |= (1 << bit)

digitalWrite(pin, LOW)  -->> PORTx &= ~(1 << bit)

pinMode(pin, OUTPUT)    -->> DDRx |= (1 << bit)

pinMode(pin, INPUT)     -->> DDRx &= ~(1 << bit)





uint8_t LCD_ReadBusy(void)
{
    static uint8_t aux;
    
    switch(lcd_ctrl.state) {
        case LCD_IDLE:
            return 0; // No está haciendo nada
            
        case LCD_READ_BUSY_START:
            if(get_time() >= lcd_ctrl.next_time) {
                // Configurar pines como entrada
                clear_bit(DDRB, LCD_BUSY);
                clear_bit(DDRB, LCD_D4_BUS_DIR);
                clear_bit(DDRB, LCD_D5_BUS_DIR);
                clear_bit(DDRB, LCD_D6_BUS_DIR);
                
                LCD_RS(LCD_FALSE);
                LCD_RW(LCD_TRUE);
                
                LCD_E(LCD_TRUE);
                lcd_ctrl.state = LCD_READ_BUSY_FIRST_HALF;
                lcd_ctrl.next_time = get_time() + 1;
            }
            break;
            
        case LCD_READ_BUSY_FIRST_HALF:
            if(get_time() >= lcd_ctrl.next_time) {
                aux = read_bit(PINB, LCD_BUSY);
                LCD_E(LCD_FALSE);
                LCD_E(LCD_TRUE);
                lcd_ctrl.state = LCD_READ_BUSY_SECOND_HALF;
                lcd_ctrl.next_time = get_time() + 1;
            }
            break;
            
        case LCD_READ_BUSY_SECOND_HALF:
            if(get_time() >= lcd_ctrl.next_time) {
                read_bit(PINB, LCD_BUSY); // Lectura dummy
                LCD_E(LCD_FALSE);
                
                if(aux) {
                    // LCD aún ocupado, repetir ciclo
                    lcd_ctrl.state = LCD_READ_BUSY_START;
                    lcd_ctrl.next_time = get_time() + 1;
                } else {
                    // LCD listo
                    lcd_ctrl.state = LCD_READ_BUSY_END;
                    lcd_ctrl.next_time = get_time() + 1;
                }
            }
            break;
            
        case LCD_READ_BUSY_END:
            if(get_time() >= lcd_ctrl.next_time) {
                // Restaurar pines como salida
                set_bit(DDRB, LCD_BUSY);
                set_bit(DDRB, LCD_D4_BUS_DIR);
                set_bit(DDRB, LCD_D5_BUS_DIR);
                set_bit(DDRB, LCD_D6_BUS_DIR);
                
                LCD_RW(LCD_FALSE);
                lcd_ctrl.state = LCD_IDLE;
                lcd_ctrl.is_busy = 0;
                return 1; // Operación completada
            }
            break;
    }
    
    return 0; // Operación en progreso
}

// Función para iniciar la lectura de busy
void LCD_StartReadBusy(void)
{
    if(lcd_ctrl.state == LCD_IDLE) {
        lcd_ctrl.state = LCD_READ_BUSY_START;
        lcd_ctrl.next_time = get_time();
        lcd_ctrl.is_busy = 1;
    }
}

// Verificar si el LCD está ocupado
uint8_t LCD_IsBusy(void)
{
    return lcd_ctrl.is_busy;
}

