# Flappy por voz · Proyecto 2 IEE2463 SEP · Grupo 9

Juego tipo Flappy Bird en una Zybo Z7-10 con la BoosterPack MKII. Este archivo es para
nosotros: explica **qué hicimos, cómo y cómo funciona**, para poder contarlo en el video
y en el informe. (El contexto detallado para la IA está en `CONTEXT.md`.)

## El juego en 30 segundos

- Un **aplauso** (micrófono) hace subir al pájaro; si no, cae por la gravedad.
- Los tubos avanzan y hay que pasar por el hueco. Cada tubo pasado = 1 punto + un **bip**.
- **Inclinar la placa** (acelerómetro) hace que los tubos vayan más rápido o más lento.
- **Apagar la luz** de la pieza (sensor OPT3001) pasa a **modo noche**: cielo negro y más
  difícil. Prender la luz vuelve a día.
- Al chocar: pantalla de fin, melodía de fin y el **récord se guarda en la microSD**.
- Al encender, por la **consola del PC** se puede elegir el volumen y el tempo de la música.

## Las 7 actividades que hacemos

Elegimos 3 AO + 4 AC. AC3, AC4 y AC5 no se hacen (en el informe van al 0 %).

| Actividad | Qué hace en el juego | Dónde está | Cómo mostrarla en el video |
| :--- | :--- | :--- | :--- |
| **AO1** pantalla + 3 sensores + 2 registros | Juego en el LCD; mic (aleteo), acelerómetro (velocidad), luz (noche). Se escriben 3 registros del OPT3001 y se leen de vuelta | `main.c`: `opt3001_configurar`, `dibujar_*`; SPI e IIC en Vivado | Menú: valores en vivo y línea `R1 R2 R3` con los registros leídos |
| **AO2** 2 timers + interrupción de luz | Timer 0 = tick del juego (30 Hz). Timer 1 = lee el ADC (200 Hz). INT del OPT3001 = cambio día/noche | `axi_timer_0/1`, `axi_gpio_luz`, `xlconcat_0`; `handler_timers`, `handler_luz` | Menú: `Int/s T0:30 T1:200`; tapar el sensor → modo NOCHE y `IntLuz` sube |
| **AO3** IP propio + función con punteros + config por UART | `axi_musica` genera el tono del buzzer. `musica_pedir_config_uart(Musica *m)` pide volumen y tempo | `ip_repo/axi_musica_1.0`, `musica.c` | Consola al encender: contestar las 2 preguntas y escuchar el cambio |
| **AC1** máquina de estados | MENÚ → JUGANDO → FIN → MENÚ | `switch (juego.estado)` en `main.c` | Jugar una partida completa |
| **AC2** structs, arreglos, punteros, macros | `Juego`, `Pajaro`, `Tubo[3]`, `Sensores`, `Musica`; funciones con `Juego *j`; `CARGA_TIMER(hz)` | `main.c`, `musica.h` | Mostrar el código en Vitis |
| **AC6** música | Melodía en el menú y en el fin, bip al sumar punto | `musica.c` (arreglo de notas) + IP | Escuchar menú, punto y fin |
| **AC7** microSD (originalidad) | Lee `record.txt` al encender y lo reescribe al batir el récord | `record_sd.c` (librería `xilffs`) | Batir el récord, apagar, prender: sigue ahí. Abrir `record.txt` en el PC |

## Cómo funciona por dentro

### Hardware (Vivado, la PL)

```
Booster ──SPI──> pantalla        <── AXI Quad SPI 0 ──┐
Booster ──SPI──> ADC (mic, acel) <── AXI Quad SPI 1 ──┤
Booster ──I2C──> OPT3001, TMP006 <── AXI IIC ─────────┤  AXI Interconnect ── PS (ARM)
OPT3001 INT ──1 bit──> AXI GPIO luz ──┐               │
AXI Timer 0 (30 Hz) ──────────────────┼─> Concat ─────┼──── IRQ 61, 62, 63 ─> GIC
AXI Timer 1 (200 Hz) ─────────────────┘               │
axi_musica (IP propio) ──PWM──> buzzer (pin T14) <────┘
System ILA: mira el bus AXI de axi_musica (solo para el informe)
```

Todo corre a **100 MHz** (reloj FCLK0 del PS). Diagrama completo:
`docs/diagrama_final.drawio` / `.png`.

### El IP `axi_musica` (lo más importante de explicar)

Es un periférico AXI4-Lite con 4 registros. El procesador escribe en ellos con
`Xil_Out32(base + offset, valor)` (base `0x43C00000`).

| Offset | Registro | Qué es |
| :--- | :--- | :--- |
| 0x00 | CTRL | bit 0 = encendido |
| 0x04 | PERIODO | cuántos ciclos de 100 MHz dura una onda de la nota |
| 0x08 | VOLUMEN | 0 a 3: cuánto rato de la onda está en '1' |
| 0x0C | ID | siempre `0x50320009`: el C lo lee al partir para saber que el IP está ahí |

Cómo genera el sonido: un **contador** cuenta de 0 hasta PERIODO−1 y vuelve a 0, sin
parar. La salida está en '1' mientras el contador es menor que PERIODO/2 (volumen 0),
PERIODO/4, /8 o /16 (volumen 3). Eso es una **onda cuadrada** de frecuencia
`100 MHz / PERIODO`. Ejemplo: La4 = 440 Hz → PERIODO = 227 273.
Volumen bajo = pulso más angosto = suena más suave.

El IP **solo toca una nota**. La melodía la decide el C: `musica_tick()` se llama 30 veces
por segundo y cada `tempo` ticks escribe la nota siguiente del arreglo.

### El programa (Vitis, el PS)

1. **Arranque:** inicia pantalla, ADC, I2C, GPIO, timers e interrupciones (GIC). Escribe
   los 3 registros del OPT3001 y los lee de vuelta. Mide el micrófono en silencio
   (promedio de 64 muestras). Monta la SD y lee el récord. Lee el ID del IP de música y
   pregunta la configuración por la consola (espera 5 s; si nadie responde, usa los
   valores por defecto).
2. **Interrupciones** (son cortas, solo levantan banderas o guardan datos):
   - Timer 0 → `bandera_tick_juego = 1`.
   - Timer 1 → lee el ADC y guarda el **pico** del micrófono (así no se pierde un aplauso
     corto entre ticks).
   - Luz → `bandera_evento_luz = 1`.
3. **Ciclo principal:** espera la bandera del tick y en cada tick avanza la música, lee
   luz y temperatura (cada 10 ticks, el I2C es lento) y ejecuta el estado actual.
4. **Aplauso:** si el pico del mic se aleja más de `MIC_UMBRAL` del reposo, es aleteo.
   Mientras suena el buzzer, el micrófono **se ignora**, porque escucha al buzzer (lo
   medimos: daba aplausos falsos). Por eso durante la partida solo suenan bips.
5. **Día/noche:** el OPT3001 compara solo la luz con una ventana. De día avisa si baja de
   la mitad de la luz que había al encender; de noche, si sube de 3/4 de esa luz. La
   diferencia (histéresis) evita que cambie
   todo el rato con luz intermedia.

### Qué es nuestro y qué se tomó (para la slide del diagrama)

| Pieza | Origen |
| :--- | :--- |
| SPI, IIC, GPIO de la pantalla y drivers `LCD_*`, `ADC`, `I2C` | Plantilla del curso (PROY02, Lab 10, AY10, AY11) |
| 2 timers + GPIO de luz + Concat + GIC | Nuestro, basado en Lab 7 / AY7 y el proyecto Snake |
| `axi_musica` | Nuestro. Plantilla AXI de Vivado (Lab 3), PWM como el `BUZZER.vhd` (AY10), registro ID como AY6 |
| `main.c`, `musica.c`, `record_sd.c` | Nuestro |
| SD | Librería `xilffs` de Xilinx (FatFs). **No se vio en el curso → punto de originalidad** |
| ILA | IP de Xilinx, usado como en Lab 5 / AY4 |

## Datos medidos (sirven para el informe y el video)

| Qué | Valor |
| :--- | :--- |
| Interrupciones por segundo | Timer 0 = 30, Timer 1 = 200 (exactos) |
| Micrófono en silencio | 510–515 (de 0–1023) |
| Temperatura de la pieza | 25–27 °C |
| Luz con la pieza oscura | 2,16 lux → interrupción y modo noche |
| Luz con la luz de la pieza prendida | ~9 lux en el sensor (por eso los límites ahora se miden al encender) |
| Escritura AXI al IP (ILA) | 3 ciclos = 30 ns; dato 0x0004A10A = Mi4 (329,6 Hz) |
| Testbench del IP | 12/100 ciclos en alto con volumen 0; 1/100 con volumen 3; apagado (EN=0) sin pulsos |
| Notas medidas con micrófono | Sol, Do5, Si4, Re5 con error < 0,2 % |
| SD | FAT32, monta y lee/escribe `record.txt` |
| Recursos y timing | 4462 LUT (25,4 %), 5983 FF (17,0 %), 3 BRAM, 1,564 W, WNS +1,833 ns |
| SD tras apagar | se leyó el récord guardado (6) |

## Pendiente

- Probar con sonido que ya no hay aplausos falsos, y calibrar `MIC_UMBRAL`,
  `ACEL_REPOSO` y `ACEL_UMBRAL` (constantes `CALIBRAR` en `main.c`).
- Capturas para el informe: Vitis con breakpoint en `handler_luz`.
- Informe: completar lo marcado `\pend` (en rojo).
- Entrega: `.zip` de Vivado + Vitis (probarlo en el otro PC), OneDrive y `9.pdf`.

## Cómo correrlo

Requisitos: Vivado/Vitis **2020.1**, repo en una ruta corta fuera de OneDrive
(ej. `C:\SEP\proyecto2`). Siempre `git pull` **antes** de editar.

- **Simular el IP:** doble clic en `scripts\sim_axi_musica.bat` (5 pruebas, deben decir OK).
- **Vivado:** `abrir_vivado.bat`. Si se cambia el hardware: *Generate Bitstream* y
  *Export Hardware* (con bitstream) a `hw\P2_SEP.xsa`.
- **Vitis:** `crear_vitis.bat` crea `vitis\` desde `hw\P2_SEP.xsa` (con la librería de la
  SD) y compila. Abrir Vitis con ese workspace y *Run As → Launch Hardware*. Consola en el
  COM de la Zybo a 115200.
- El código se edita en `vitis_src\` (lo que se versiona) y se copia a `vitis\P2_app\src`.
- Si `vivado\` se rompe: borrarla y correr `regenerar_vivado.bat` (scripts 01, 02, 05, 03).

## Estructura

| Ruta | Contenido |
| :--- | :--- |
| `vitis_src/` | C: `main.c`, `musica.c/.h`, `record_sd.c/.h` (nuestros) y drivers de la plantilla |
| `ip_repo/axi_musica_1.0/` | IP propio (VHDL en `hdl/`) |
| `sim/tb_axi_musica.vhd` | Testbench del IP |
| `vivado/`, `hw/P2_SEP.xsa` | Proyecto de Vivado y hardware exportado |
| `constraints/` | Pines (T14 buzzer, U15 INT de luz, SPI, I2C) |
| `scripts/` | Tcl: 01–02 avance, 05 hardware final, 03 compilar, 04 Vitis |
| `docs/diagrama_final.*` | Diagrama de bloques |
| `docs/informe/` | Informe en LaTeX (subir la carpeta a Overleaf) |
| `CONTEXT.md` | Contexto completo para la IA |
