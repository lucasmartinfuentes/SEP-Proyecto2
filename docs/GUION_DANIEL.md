# Parte de Daniel · qué entender y qué explicar

Tu parte del video son las **slides 9 a 19**: cada actividad con su código, el testbench y el
ILA. Son unos **5–6 minutos** y **no necesitas la placa**: todo se muestra con las slides y con
Vivado y Vitis abiertos en tu PC.

Slides: https://claude.ai/artifact/J8cuDuU63HSEKPdkr3NhEv (cada slide dice arriba quién la
presenta, y las notas del presentador tienen lo mismo que este archivo).

Orden del video: Lucas (slides 1–8: idea, diagramas, checklist y block design) → **tú (9–19)** →
Lucas (20: demo en la placa).

---

## 1. Preparar tu PC (una vez, ~10 min)

1. `git pull` en la carpeta del repo.
2. **Vivado:** doble clic en `abrir_vivado.bat`. Abre `vivado/P2_SEP.xpr`; en *Open Block
   Design* se ve el diseño `DEMO`. No hace falta generar el bitstream para mostrarlo.
3. **Vitis:** doble clic en `crear_vitis.bat` (3–5 min). Después abre Vitis 2020.1 con el
   workspace `<repo>\vitis`. El código está en `P2_app/src`.
4. **Testbench:** doble clic en `scripts\sim_axi_musica.bat`. Tiene que imprimir 4 líneas
   `OK` y `FIN de la simulacion`. Sirve para grabarlo en la slide 14.
5. Abre las slides y ponlas en pantalla completa con *Presentar*.

Si algo de esto falla, igual puedes grabar todo con las slides: el código importante ya está en
ellas.

---

## 2. Lo mínimo que tienes que entender

No hace falta saberse el código entero. Con estas ideas puedes explicar todo y contestar si te
preguntan.

**PS y PL.** La Zybo tiene dos partes: el **PS** (procesador ARM, corre nuestro C en Vitis) y la
**PL** (lógica programable, los bloques que armamos en Vivado). El PS habla con cada bloque de
la PL por el bus **AXI4-Lite** de 32 bits.

**Registros y `Xil_Out32` / `Xil_In32`.** Cada bloque AXI tiene una dirección base y unos
registros. Escribir un registro desde C es `Xil_Out32(base + offset, valor)` y leerlo es
`Xil_In32(base + offset)`. Así controlamos nuestro IP de música (base `0x43C00000`).

**IP Core propio (`axi_musica`).** Es un bloque nuestro en VHDL. Partió de la plantilla AXI que
genera Vivado (como en el Lab 3) y le agregamos la lógica que genera el sonido. Tiene 4
registros: CTRL (encendido), PERIODO (qué nota), VOLUMEN (0 a 3) e ID (un número fijo de solo
lectura, para comprobar que el IP responde).

**Cómo suena una nota (PWM).** Un contador cuenta de 0 a PERIODO y vuelve a 0: cada vuelta es
una onda, así que la frecuencia es **f = 100 MHz / PERIODO**. Por ejemplo, La4 = 440 Hz →
PERIODO = 227 273. La salida está en '1' una parte de cada vuelta: esa parte es el volumen
(12,5 %, 6,25 %, 3,1 % o 1,6 %).

**Interrupciones.** En vez de preguntar todo el rato "¿pasó algo?", el hardware avisa al
procesador. Tenemos 3: Timer 0 (30 veces por segundo, un "tick" del juego), Timer 1 (200 veces
por segundo, lee el micrófono y el acelerómetro) y el sensor de luz (avisa cuando la luz sale
de un rango). Las 3 entran por un bloque **Concat** al **GIC**, el controlador de
interrupciones del ARM, con los números 61, 62 y 63. Los *handlers* (las funciones que atienden
la interrupción) son cortos: solo levantan una bandera, y el ciclo principal hace el trabajo.

**Timers en cuenta descendente.** El timer parte de un valor de carga y baja hasta 0; al llegar
interrumpe y se recarga solo. La carga es reloj / frecuencia: 100 MHz / 30 Hz para el Timer 0.

**Sensores.** El micrófono y el acelerómetro van a un **ADC** de 10 bits (valores 0 a 1023),
que se lee por **SPI**. El sensor de luz **OPT3001** y el de temperatura se leen por **I2C**.
Del OPT3001 escribimos 3 registros internos: configuración, límite bajo y límite alto. Cuando la
luz sale de esos límites, su pin INT avisa y genera la interrupción.

**Máquina de estados.** El juego tiene 3 estados: MENÚ, JUGANDO y GAME OVER. En cada tick se
ejecuta el estado actual; un aplauso o un choque cambian de estado.

**Structs, punteros y macros (AC2).** Los datos del juego están en structs (`Juego`, `Pajaro`,
`Tubo`, `Sensores`, `Musica`). Las funciones reciben un puntero al struct para poder
modificarlo (`juego_actualizar(Juego *j, ...)`). Las macros son constantes con nombre
(`#define HUECO_ALTO 52`).

**Testbench.** Un archivo VHDL que prueba el IP en simulación, sin placa: hace de procesador,
escribe registros por AXI y mide la salida.

**ILA.** Un "osciloscopio" dentro de la FPGA: graba señales reales mientras la placa funciona y
se ven en Vivado. Lo pusimos mirando el bus AXI de nuestro IP.

**microSD con xilffs.** `xilffs` es la librería de Xilinx para leer y escribir archivos FAT en
la SD (por dentro usa FatFs). **No se vio en el curso**: es nuestro punto de originalidad.

---

## 3. Números que conviene tener a mano

| Dato | Valor |
| :--- | :--- |
| Tick del juego (Timer 0) | 30 Hz → cada 33 ms |
| Muestreo del ADC (Timer 1) | 200 Hz |
| IRQ de Timer 0, Timer 1 y luz | 61, 62 y 63 |
| Dirección del IP `axi_musica` | `0x43C00000` |
| Registro ID | `0x50320009` |
| Configuración del OPT3001 | `0xC410` (medición continua, modo ventana, INT activo en bajo) |
| Límites de luz | noche bajo la mitad de la luz al encender; día sobre 3/4 |
| Volumen | 0 = 12,5 %, 1 = 6,25 %, 2 = 3,1 %, 3 = 1,6 % del período en alto |
| Testbench | vol 0 → 12 de 100 ciclos en alto; vol 3 → 1 de 100 |
| ILA | una escritura AXI toma 3 ciclos = 30 ns |
| Pantalla | 128×128 píxeles, color RGB565 (16 bits) |

---

## 4. Slide por slide

Para cada actividad: la slide, y si alcanza, **Vitis o Vivado abiertos en ese código**. El
enunciado pide "mostrar en Vivado/Vitis dónde se implementó cada actividad", así que abrir el
archivo real vale más que solo la slide.

### 9 · Separador (5 s)
> Ahora mostramos dónde se implementó cada actividad, en Vivado y en Vitis.

### 10 · AO1: pantalla y sensores (40 s)
**Abrir:** `main.c`, función `opt3001_configurar` (línea ~539).
> La pantalla de 128 por 128 muestra el juego y, en el menú, los valores de los sensores en
> vivo. Usamos tres sensores: el micrófono para que el pájaro aletee, el acelerómetro para la
> velocidad de los tubos y el sensor de luz para el modo noche. Del sensor de luz OPT3001
> escribimos tres registros por I2C: la configuración, en la dirección 0x01, con el valor
> 0xC410, y los límites bajo y alto, en 0x02 y 0x03. Después los leemos de vuelta para
> comprobar que quedaron escritos, y se ven en el menú como R1, R2 y R3.

### 11 · AO2: interrupciones (45 s)
**Abrir:** `main.c`, `init_timers` (~412), `init_interrupciones` (~438) y `handler_timers` (~490).
> Usamos dos AXI Timer en cuenta descendente: el Timer 0 interrumpe 30 veces por segundo y
> marca el tick del juego, y el Timer 1 interrumpe 200 veces por segundo y lee el ADC. El
> Timer 1 guarda el valor más alto del micrófono entre ticks, para no perder aplausos cortos.
> La tercera interrupción es del sensor de luz: su pin INT entra por un AXI GPIO. Las tres
> pasan por el Concat al controlador de interrupciones, con los números 61, 62 y 63. Los
> handlers son cortos: solo levantan banderas, y el ciclo principal hace el trabajo. En el
> menú se ve que llegan 30 y 200 interrupciones por segundo.

### 12 · AO3: IP axi_musica (50 s)
**Abrir en Vivado:** `ip_repo/axi_musica_1.0/hdl/axi_musica_v1_0_S00_AXI.vhd`, desde
`-- Add user logic here` (~línea 402).
> Este es nuestro IP Core, axi_musica. Tiene cuatro registros: CTRL para encenderlo, PERIODO
> para la nota, VOLUMEN de 0 a 3, y un ID de solo lectura. La lógica es un contador que
> cuenta de 0 hasta PERIODO y vuelve a 0: cada vuelta es una onda, así que la frecuencia es
> 100 MHz dividido por PERIODO. Por ejemplo, para un La de 440 Hz, PERIODO vale 227 273. El
> volumen es cuánto rato de cada onda la salida está en 1: un octavo con volumen 0, hasta un
> sesentaicuatroavo con volumen 3. La salida va al buzzer de la BoosterPack.

### 13 · AO3: configuración por UART (40 s)
**Abrir:** `musica.c`, `musica_pedir_config_uart` (~114) y `musica_init` (~94).
> La otra parte de AO3 es configurar el hardware desde la consola del PC. La función
> musica_pedir_config_uart recibe un puntero a la estructura Musica. Al encender pregunta por
> la UART el volumen y el tempo, revisa que estén en rango y escribe el volumen en el registro
> del IP con Xil_Out32. Si nadie contesta en 5 segundos, sigue con valores por defecto, así el
> juego igual parte. Antes, musica_init lee el registro ID para confirmar que el IP responde.

### 14 · AO3: testbench (30 s)
**Mostrar:** `sim/tb_axi_musica.vhd` o la consola de `scripts\sim_axi_musica.bat` con los OK.
> Para validar el IP hicimos un testbench que hace de procesador: escribe y lee los registros
> por AXI y cuenta cuántos ciclos la salida está en alto. Con una nota de 100 ciclos, el ID se
> leyó bien, con volumen 0 la salida estuvo en alto 12 de 100 ciclos, con volumen 3 estuvo 1
> de 100, y apagado no hubo pulsos.

### 15 · AC1: máquina de estados (30 s)
**Abrir:** `main.c`, `switch (juego.estado)` (~324).
> La máquina de estados está en este switch, que corre en cada tick. En el menú suena la
> melodía y se muestran los sensores; con un aplauso se pasa a jugar. Al chocar se pasa a
> GAME OVER, que toca la melodía de fin y guarda el récord si se batió. Con otro aplauso se
> vuelve al menú, pero solo después de 1,5 segundos, para que el ruido del choque no cuente.

### 16 · AC2: structs, punteros y macros (30 s)
**Abrir:** `main.c`, los `typedef struct` (~125–154) y `juego_actualizar` (~650).
> Los datos están en structs: Pájaro, Tubo, Sensores, Juego y Musica, y los tubos son un
> arreglo de tres. Las funciones reciben punteros, como juego_actualizar, que recibe un
> puntero al juego, u opt3001_leer_reg, que devuelve el valor leído por un puntero. Y usamos
> macros, por ejemplo para la frecuencia de los timers y el tamaño del hueco.

### 17 · AC6: música (40 s)
**Abrir:** `musica.c`, el arreglo `canciones` (~44) y `musica_tick` (~135).
> Cada canción es un arreglo de notas, y cada nota es su período en ciclos de 100 MHz. El IP
> solo toca una nota; la función musica_tick, que corre 30 veces por segundo, decide cuál toca
> y la escribe en el registro PERIODO. El menú y el fin tienen su melodía, y en la partida
> suena un bip cada vez que se suma un punto. Un problema que tuvimos: el micrófono está en la
> misma placa y escucha al buzzer, así que contaba aplausos falsos. Lo resolvimos ignorando el
> micrófono mientras suena una nota, y en la partida solo hay bips.

### 18 · AC7: microSD, originalidad (40 s)
**Abrir:** `record_sd.c` completo (es corto) y, en Vitis, el BSP con `xilffs` habilitada.
> El récord se guarda en el archivo record.txt de la microSD. Al encender se monta la tarjeta
> con f_mount y se lee el récord con f_read; cuando se bate, se reescribe con f_open, f_write
> y f_close. Usamos la librería xilffs de Xilinx, que por dentro es FatFs, habilitada en el
> BSP de Vitis. Esto no se vio en el curso: lo aprendimos del ejemplo xilffs_polled_example.c
> de Xilinx y de la documentación de FatFs. Ese es nuestro punto de originalidad.

**Importante:** la rúbrica da 1 punto por originalidad **solo si se dicen las referencias**. No
te saltes el nombre del ejemplo y de FatFs.

### 19 · ILA con el juego corriendo (40 s)
**Mostrar:** la slide (la captura ya está hecha; no necesitas la placa).
> Para validar el IP en hardware pusimos un System ILA mirando su bus AXI. Con el juego
> corriendo, abrimos el Hardware Manager sin reprogramar la placa y pusimos el trigger en una
> escritura al registro PERIODO. Se ve la escritura completa en 3 ciclos, 30 nanosegundos:
> primero el procesador pone la dirección y el dato, luego el IP los acepta y al final
> responde OKAY. El dato, 0x0004A10A, son 303 370 ciclos, que es la nota Mi de 329,6 Hz, la que
> tocaba la melodía en ese momento.
>
> Ahora Lucas muestra la demo en la placa.

---

## 5. Si te preguntan

**¿Por qué dos timers y no uno?** El juego necesita 30 ticks por segundo, pero un aplauso dura
pocos milisegundos y se perdería. El Timer 1 muestrea a 200 Hz y guarda el pico.

**¿Por qué los handlers solo levantan banderas?** Si un handler dibuja en la pantalla o usa el
I2C, que son lentos, se pierden otras interrupciones. Se hace corto y el trabajo va en el
ciclo principal.

**¿Qué es el registro ID?** Un valor fijo, `0x50320009`, que no se puede escribir. Al encender
lo leemos: si vale eso, el IP está en la dirección correcta.

**¿Por qué el volumen es tan bajo (12,5 % como máximo)?** Con 50 % el buzzer sonaba muy fuerte.
Mientras menos tiempo está en alto la salida, más suave suena.

**¿Qué diferencia hay entre ILA y VIO?** El ILA solo **mira** y graba señales; el VIO además
puede **escribir** señales desde el PC. Nosotros usamos solo el ILA, por eso la AC5 no la
contamos.

**¿Qué actividades no hicieron?** AC3 (dos periféricos extra), AC4 (boot desde la memoria de la
Zybo) y AC5 (VIO e ILA juntos). Preferimos que las 7 elegidas funcionaran bien.

**¿Qué archivos son de ustedes?** `main.c`, `musica.c/.h`, `record_sd.c/.h`, la lógica de
usuario de `axi_musica_v1_0_S00_AXI.vhd` y `tb_axi_musica.vhd`. De la plantilla solo cambiamos
`Delay.c` y `LCD_GUI.h`, un cambio mínimo en cada uno para que compilara.

---

## 6. Al grabar

- [ ] Grabar con OBS la pantalla, sin cámara a personas (lo pide el enunciado).
- [ ] Cada slide con su archivo abierto en Vitis o Vivado, con zoom para que se lea el código.
- [ ] Hablar claro y sin repetir lo que ya explicó Lucas (la rúbrica castiga la redundancia).
- [ ] Apuntar a ~5–6 min. El video completo debe durar entre 5 y 15 min; pasado 15 es nota
      mínima.
- [ ] Terminar con "Ahora Lucas muestra la demo" para que el corte sea limpio.
