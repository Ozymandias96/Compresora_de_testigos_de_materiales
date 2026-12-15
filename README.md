# Compresora de testigos

Firmware para un dispositivo de ensayo de compresión de testigos de distintos
materiales. El sistema acciona dos motores paso a paso mediante drivers externos
y tornillos de avance trapezoidal, mide la carga con dos celdas conectadas a
convertidores HX711 y envía mensajes y lecturas por UART.

El firmware está diseñado para el microcontrolador **dsPIC30F3014**. La
configuración del proyecto especifica el oscilador HS, una frecuencia de
20 MHz y comunicación UART a 9600 baudios.

> **Importante:** este proyecto no sustituye un equipo de ensayo certificado.
> Calibre las celdas y la mecánica antes de usarlo. La rutina de ensayo no
> implementa límites de carga ni una entrada de parada de emergencia por
> hardware; incorpore protecciones independientes adecuadas para el equipo y
> para el operador.

## Hardware y conexiones

| Función | Señal | Pin del dsPIC |
|---|---|---|
| Motor 1 | Enable | RB0 |
| Motor 1 | Dirección | RB1 |
| Motor 1 | Paso | RB2 |
| Motor 2 | Enable | RB3 |
| Motor 2 | Dirección | RB4 |
| Motor 2 | Paso | RB5 |
| Celda 1 / HX711 | Reloj (SCK) | RD3 |
| Celda 1 / HX711 | Datos (DOUT) | RA11 |
| Celda 2 / HX711 | Reloj (SCK) | RB9 |
| Celda 2 / HX711 | Datos (DOUT) | RB10 |

Los motores requieren drivers adecuados; no se conectan directamente al
dsPIC. Verifique la alimentación, la lógica de habilitación y el sentido de
movimiento de cada driver con la electrónica real. UART1 se configura a
**9600 baudios, 8 bits, sin paridad y 1 bit de parada (8N1)**. Use el pinout
UART1 correspondiente al encapsulado y al diseño de la placa.

## Compilación y programación

El proyecto está configurado para **MPLAB X** y **XC16** (la configuración
guardada indica XC16 1.35), con el dsPIC30F3014 como dispositivo y PICkit 2
como herramienta de programación.

1. Abra el proyecto en MPLAB X.
2. Seleccione la configuración `default` y compile.
3. Programe el dsPIC con la herramienta compatible conectada a la placa.

El proyecto incluye un `Makefile` generado por MPLAB X. Los directorios
`build/`, `dist/` y `debug/` contienen artefactos generados y no se versionan;
MPLAB X los creará al compilar. La configuración privada de usuario de
`nbproject/private/` y el archivo `nbproject/Makefile-local-default.mk`
(que contiene rutas locales de herramientas) tampoco se incluyen.

## Uso por UART

Abra un terminal serial a **9600 8N1**. Al iniciar, el firmware lee ambos
convertidores, tara las dos celdas y muestra mensajes de estado. Los comandos
de un carácter se ejecutan al recibir ese carácter. Los comandos con parámetros
esperan números enteros en ASCII; separe los valores con comas, espacios u
otros caracteres no numéricos y termine la secuencia con un carácter
delimitador, por ejemplo `CR` o `LF`.

| Comando | Acción |
|---|---|
| `0` | Vacía el buffer de recepción UART. |
| `1` | Mueve ambos motores en dirección `UP`, 100 pasos, con retardo de 1000 µs. |
| `2` | Mueve ambos motores en dirección `DOWN`, 100 pasos, con retardo de 1000 µs. |
| `A` | Mueve en dirección `UP` usando los parámetros de movimiento manual. |
| `B` | Mueve en dirección `DOWN` usando los parámetros de movimiento manual. |
| `C` | Configura el retardo (µs) y la cantidad de pasos para `A` y `B`. |
| `X` | Inicia una prueba con retardo, incremento de desplazamiento y desplazamiento máximo. |
| `Z` | Vuelve a tarar las celdas y transmite las lecturas actuales en kg. |
| `E` | Solicita detener una prueba `X`; se procesa entre incrementos de desplazamiento. |

### Parámetros y ejemplos

- `C,<retardo_us>,<pasos>` configura el movimiento manual. Por ejemplo,
  `C,100,200` fija un retardo de 100 µs y 200 pasos. Los valores iniciales son
  100 µs y 100 pasos.
- `X,<retardo_us>,<incremento_um>,<maximo_mm>` inicia una prueba. Por ejemplo,
  `X,100,100,10` configura un retardo de 100 µs, incrementos de 100 µm y un
  máximo de 10 mm.
- Durante la prueba, enviar `E` solicita la detención. La rutina comprueba el
  buffer después de completar cada incremento y leer las celdas; por tanto, no
  es una parada instantánea ni reemplaza una parada de emergencia física.

En una prueba `X`, los incrementos menores de 10 µm se ajustan a 10 µm. El
firmware suma las lecturas escaladas de ambas celdas y transmite una lectura
por incremento. Al terminar, mueve los motores de regreso según los pasos
ejecutados y transmite una lista de valores de deformación en mm. Las líneas
de datos se envían como texto ASCII, con salto de línea CR/LF; los valores
flotantes usan coma como separador decimal.

## Calibración

Al iniciar y al recibir `Z`, el firmware tara cada celda usando 20 lecturas.
La conversión a unidades utiliza los factores fijados en `main.c` (60060 para
la celda 1 y 40060 para la celda 2). Estos son valores de configuración del
firmware, no una calibración universal: ajústelos según las celdas, los
amplificadores y las cargas patrón del montaje. Las lecturas que el código
etiqueta como `kg` representan unidades escaladas por esos factores; no son
una medida directa de fuerza en newtons.

El desplazamiento se infiere de los pasos comandados y del incremento
solicitado. La precisión real depende del paso del tornillo, la configuración
del driver, la transmisión y el posible deslizamiento; no se mide con un
sensor de posición.

## Código fuente

- `main.c`: inicialización, comandos UART y secuencia de prueba.
- `driverPAP.c` / `driverPAP.h`: control de señales de paso, dirección y enable.
- `HX711.c` / `HX711.h`: lectura, tara y escalado de los convertidores HX711.
- `funcionesUART.c` / `funcionesUART.h`: UART1, impresión y lectura de parámetros.
- `BufferRing.c` / `BufferRing.h`: buffer circular para recepción UART por interrupción.
- `config.c` / `config.h`: configuración y acceso a pines de entrada/salida.
