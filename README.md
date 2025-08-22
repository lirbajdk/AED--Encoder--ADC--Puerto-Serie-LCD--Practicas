
# titulo
## subtitulo
### subsubtitulo

# Trabajo práctico N°3: lectura de encoder rotativo incremental (en cuadratura)

1.  Leer los pulsos provenientes del encoder indicando los mismos en un led
2.  Leer los pulsos provenientes del encoder indicando en un led los pulsos y en otro el sentido de giro (encendido GIRO DERECHA, apagado GIRO IZQUIERDA)
3.  Con el giro del encoder in/decrementar la cuenta binaria representada en 4 bits en los leds
4.  Con el giro del encoder in/decrementar la cuenta decimal de 0 a 9 en un display 7 segmentos
5.  Con el giro del encoder in/decrementar la cuenta decimal de 00 a 99 en 2 display 7 segmentos y memorizar un valor del rango cada vez que se pulsa el eje (memorice en RAM 5 valores como mínimo). Presionado un pulsador en un puerto a elección se visualiza el valor almacenado luego de cada accionamiento.
6.  Utilizando sus funciones de multiplexado (TP N°1) realice un temporizador regresivo de 59 minutos 59 segundos, donde el encoder permita configurar el valor desde donde se inicia el tiempo descendente. La cuenta regresiva inicia al pulsar el eje del encoder. Si al momento de descontar se pulsa nuevamente, el mismo pone en pausa la cuenta y solo la reinicia si se vuelve a pulsar. Al finalizar la cuenta todos los display parpadean colocando 88:88 a ritmo de 500ms durante 10 segundos, luego de esto el temporizador vuelve al valor configurado inicialmente (debe permitir modificaciones). Se recomienda diseñar/diagramar el funcionamiento (en papel y lápiz) utilizando diagramas de estados:

