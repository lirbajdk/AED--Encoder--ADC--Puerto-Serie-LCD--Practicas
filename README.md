
# titulo
## subtitulo
### subsubtitulo

# Trabajo Integrador (MPE III, AED III, LE II) 6TO año 2025. 
## Termometro Digital 

### EJEMPLO DE FUNCIONAMIENTO

    valor actual    --> 25

    valor seteado   --> 30

        histeresys del valor seteado +/- 3.1415926
        
            Histeresys SUPERIOR     --> 33.1215926
            Histeresys INFERIOR     --> 26,8584074

como valor medido (actual) es < al seteado, prendo todos los actuadores (VENTILADOR Y CALOVENTOR).
en algún momento el valor medido llega a 27° está dentro del rango de histeresis, sigo igual hasta llegar al valor seteado desde abajo 


digitalRead(pin)        -->> (PINx & (1 << bit)) ? HIGH : LOW

digitalWrite(pin, HIGH) -->> PORTx |= (1 << bit)

digitalWrite(pin, LOW)  -->> PORTx &= ~(1 << bit)

pinMode(pin, OUTPUT)    -->> DDRx |= (1 << bit)

pinMode(pin, INPUT)     -->> DDRx &= ~(1 << bit)

