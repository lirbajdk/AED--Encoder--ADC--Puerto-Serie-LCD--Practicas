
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