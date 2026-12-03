# Guion del video · Flappy por voz · Grupo 9

Slides: https://claude.ai/artifact/J8cuDuU63HSEKPdkr3NhEv (cada slide dice arriba quién la
presenta; las notas del presentador tienen lo mismo que este archivo).

**Duración objetivo: 10–12 min** (mínimo 5, máximo 15; pasado 15 se evalúa con nota mínima).
**Sin personas en cámara:** solo la pantalla del PC y la Zybo. Grabar con OBS, unir y poner
textos con VSDC / Clipchamp / FilmForth.

## Reparto

| Orden | Quién | Slides | Tiempo | Qué graba |
| :---: | :--- | :--- | :---: | :--- |
| 1 | **Lucas** | 1–8: portada, juego, diagrama, bloques propios/externos, flujo, checklist y block design en Vivado | ~4 min | Slides + Vivado abierto en el block design |
| 2 | **Daniel** | 9–19: las 7 actividades con su código, testbench e ILA (detalle en `GUION_DANIEL.md`) | ~5–6 min | Slides + Vivado/Vitis en su PC (no necesita la placa) |
| 3 | **Lucas** | 20: demo | ~2 min | Cámara a la Zybo + consola del PC |

Un solo cambio de persona en cada sentido. Cada uno graba su parte por separado y después
se unen.

Lo que pide la rúbrica y dónde se cumple:

| Pide | Dónde |
| :--- | :--- |
| Diagrama de bloques en 1–3 slides, marcando qué es propio y qué no | Lucas, slides 3–5 (diagrama, propios, externos) |
| Lista de las 10 actividades con su check | Lucas, slide 7 |
| Vivado/Vitis: bloques conectados y dónde está cada actividad | Lucas, slide 8 (block design) y Daniel, slides 10–19 |
| Funcionamiento en la Zybo | Lucas, slide 20 |
| Originalidad: algo no visto, con su referencia | Daniel, slide 18 (SD con `xilffs`) |

---

## Parte 1 · Lucas (~4 min)

### 1. Portada (10 s)
"Somos el grupo 9, Lucas Martin y Daniel Haddad. Nuestro proyecto es **Flappy por voz**."

### 2. El juego (40 s)
- Es un Flappy Bird que se controla con el cuerpo y el ambiente, no con botones.
- **Aplauso** → el pájaro sube (micrófono). Si no, cae.
- **Inclinar la placa** → los tubos van más rápido o más lento (acelerómetro).
- **Apagar la luz** → modo noche, más difícil (sensor OPT3001).
- **Música** generada por un IP Core nuestro; **récord** guardado en la microSD.
- Se basa en Flappy Bird; nuestro aporte es el control por sensores, la música por IP propio
  y el récord en la SD.

### 3. Diagrama del sistema (50 s)
Recorrer de izquierda a derecha y leer los datos de las flechas:
- Booster → PL: imagen RGB565 de 16 bits por SPI, muestras de 10 bits del ADC, registros de
  16 bits por I2C, aviso de luz de 1 bit.
- PL ↔ PS: AXI4-Lite de 32 bits; 3 interrupciones (IRQ 61, 62, 63).
- `axi_musica` → buzzer: PWM de 1 bit (pin T14).
- PC: consola UART para configurar la música; JTAG para el ILA. microSD: `record.txt`.
- Los colores son las actividades y la cursiva dice de dónde sale cada bloque.

### 4. Bloques propios (30 s)
- **axi_musica:** IP AXI4-Lite con 4 registros (encendido, período de la nota, volumen e ID).
  Partimos de la plantilla AXI de Vivado (Lab 3); el PWM se basa en el `BUZZER.vhd` de la
  AY10 y el registro ID de solo lectura en la AY6.
- **En C:** `main.c` (juego, estados, sensores, dibujo, interrupciones), `musica.c` y
  `record_sd.c`. Más el testbench del IP.

### 5. Bloques externos (30 s)
- IP de Xilinx: ZYNQ7, AXI Interconnect, Processor System Reset, timers, GPIO, Concat, ILA.
- Plantilla del proyecto: los SPI, IIC y GPIO de la pantalla, y los drivers de pantalla, ADC
  e I2C (Lab 10, AY10, AY11).
- La conexión timers + GPIO de luz + Concat se armó como en el Lab 7 y el proyecto Snake.
- La librería `xilffs` para la SD no se vio en el curso (Daniel la explica).

### 6. Diagrama de flujo (40 s)
- **Arranque:** iniciar periféricos → escribir los registros del sensor de luz y medir la luz
  de la pieza → medir el micrófono en silencio → leer el récord de la SD → preguntar volumen
  y tempo por la consola → partir los timers.
- **Interrupciones:** solo levantan banderas (el Timer 1 además lee el ADC).
- **Ciclo principal:** si llegó un evento de luz, cambia día/noche; en cada tick de 33 ms
  avanza la música, lee luz y temperatura, y ejecuta el estado actual.
- **Máquina de estados:** menú → (aplauso) → jugando → (choque) → fin → (aplauso tras 1,5 s)
  → menú.
- Mientras suena el buzzer el micrófono se ignora, porque lo escucha.

### 7. Checklist (20 s)
"Logramos las 3 obligatorias y 4 complementarias: AC1, AC2, AC6 y AC7. No hicimos AC3, AC4
ni AC5."

### 8. Block design en Vivado (30 s)
Mostrar **Vivado abierto en el block design DEMO** con zoom. Ya no repetir qué hace cada bloque
(eso fue la slide 3, el diagrama): mostrar que son los mismos bloques y cómo se conectan.
- Izquierda: el **ZYNQ7** y el **AXI Interconnect**, que lleva el bus AXI a cada periférico.
- **Concat:** junta las 3 interrupciones (2 timers y la luz) y las entrega al procesador.
- Cerrar: "Ahora Daniel muestra dónde está cada actividad en Vivado y Vitis."

---

## Parte 2 · Daniel (~5–6 min)

Para cada actividad: la slide y, si alcanza, **Vitis o Vivado abiertos en ese código**.

### 9. Separador (5 s)
"Ahora mostramos dónde se implementó cada actividad."

### 10. AO1 · Pantalla y sensores (40 s)
- La pantalla de 128×128 muestra el juego y, en el menú, los sensores en vivo.
- 3 sensores: micrófono (aleteo), acelerómetro (velocidad) y luz (modo noche).
- Del sensor de luz OPT3001 escribimos 3 registros por I2C: configuración (0x01 = 0xC410) y
  los 2 límites (0x02 y 0x03). Los leemos de vuelta y se ven en el menú como R1, R2, R3.
- Código: `main.c`, función `opt3001_configurar`.

### 11. AO2 · Interrupciones (45 s)
- 2 AXI Timer en cuenta descendente: Timer 0 a 30 Hz (tick del juego) y Timer 1 a 200 Hz
  (lee el ADC y guarda el pico del micrófono para no perder aplausos cortos).
- Interrupción del sensor de luz: su pin INT entra por un AXI GPIO.
- Las 3 pasan por el Concat al GIC (IDs 61, 62, 63). Los handlers son cortos: solo banderas.
- En el menú se ve `Int/s T0:30 T1:200`.
- Código: `init_timers`, `init_interrupciones`, `handler_timers`, `handler_luz`.

### 12. AO3 · IP axi_musica (50 s)
Mostrar en Vivado `ip_repo/axi_musica_1.0/hdl/axi_musica_v1_0_S00_AXI.vhd`, parte *user logic*.
- 4 registros: CTRL (encendido), PERIODO (la nota), VOLUMEN (0 a 3), ID (0x50320009).
- Un contador cuenta de 0 a PERIODO y vuelve a 0: cada vuelta es una onda, así que
  **f = 100 MHz / PERIODO** (La4 = 440 Hz → 227 273).
- El volumen es cuánto rato de la onda está en '1': 12,5 %, 6,25 %, 3,1 % o 1,6 %.

### 13. AO3 · Configuración por UART (40 s)
- `musica_pedir_config_uart(Musica *m)`: función con **argumento puntero** que pide volumen y
  tempo por la consola, revisa el rango y escribe el registro con `Xil_Out32`.
- Espera 5 s: si nadie contesta, sigue con valores por defecto.
- `musica_init` lee el ID del IP para confirmar que responde.

### 14. AO3 · Testbench (30 s)
- El testbench (`sim/tb_axi_musica.vhd`) hace de procesador: escribe y lee los registros por
  AXI y cuenta los ciclos en alto.
- Resultados: ID correcto; volumen 0 → 12 de 100 ciclos en alto; volumen 3 → 1 de 100;
  apagado → sin pulsos. Se puede mostrar `scripts\sim_axi_musica.bat` imprimiendo OK.

### 15. AC1 · Máquina de estados (30 s)
- `switch (juego.estado)` en `main.c`, corre en cada tick.
- MENÚ (aplauso) → JUGANDO (choque) → FIN (aplauso tras 1,5 s) → MENÚ.

### 16. AC2 · Structs, punteros y macros (30 s)
- Structs `Juego`, `Pajaro`, `Tubo`, `Sensores`, `Musica`; arreglo `tubos[3]`.
- Funciones con punteros: `juego_actualizar(Juego *j, ...)`, `opt3001_leer_reg(u8, u16 *)`.
- Macros: `FREC_JUEGO_HZ`, `CARGA_TIMER(hz)`, `HUECO_ALTO`.

### 17. AC6 · Música (40 s)
- Cada canción es un arreglo de notas (período a 100 MHz). El IP solo toca una nota;
  `musica_tick` (30 veces por segundo) decide cuál y la escribe en PERIODO.
- Melodía en el menú y el fin; bip al sumar un punto.
- Problema real: el micrófono escucha al buzzer y daba aplausos falsos. Solución: el
  micrófono se ignora mientras suena una nota, y la partida solo tiene bips.

### 18. AC7 · microSD, originalidad (40 s)
- El récord se guarda en `record.txt`: `f_mount` y `f_read` al encender, `f_open`, `f_write`
  y `f_close` al batirlo.
- Librería **xilffs** de Xilinx (FatFs), habilitada en el BSP de Vitis.
- **No se vio en el curso:** se aprendió del ejemplo `xilffs_polled_example.c` de Xilinx y
  la documentación de FatFs. Ese es nuestro punto de originalidad.

### 19. ILA con el juego corriendo (40 s)
- System ILA mirando el bus AXI del IP. Con el juego corriendo, Hardware Manager sin
  reprogramar, trigger en una escritura a la dirección 0x4 (PERIODO).
- (1) el procesador pone dirección y dato, (2) el IP acepta, (3) responde OKAY: **3 ciclos,
  30 ns**. El dato 0x0004A10A = 303 370 ciclos = Mi4 (329,6 Hz), la nota que tocaba.
- "Ahora Lucas muestra la demo."

---

## Parte 3 · Lucas · Demo en la Zybo (~2 min)

Cámara a la placa y la consola del PC en un costado. **Silencio al encender** (se mide el
micrófono en reposo).

1. **Encender / cargar desde Vitis:** en la consola se ven los registros del OPT3001, la luz
   medida, "SD ok" y "Record: N".
2. **Configurar** por la consola (AO3): apenas sale "Configurar musica?", apretar una tecla
   antes de 5 s y después elegir volumen (0–3) y tempo (2–9).
3. **Menú:** suena la melodía (AC6). Zoom a `Int/s T0:30 T1:200` (AO2) y `R1 R2 R3` (AO1).
4. **Inclinar la placa:** cambia `Vel` (acelerómetro).
5. **Tapar el sensor de luz:** en el menú cambia a `Modo:NOCHE` y sube `IntLuz` (interrupción
   de luz). Destaparlo para volver a día.
6. **Esperar que termine la melodía y aplaudir:** parte el juego (AC1). Jugar unos tubos: bip
   en cada punto.
7. **Chocar:** GAME OVER y melodía de fin. Si se batió, se guarda el récord.
8. **Apagar, prender y volver a cargar desde Vitis:** el récord sigue (AC7). Sin la AC4, el
   programa se pierde al apagar, pero el récord queda en la SD.

---

## Antes de grabar

- [ ] Daniel: `git pull`, abrir Vivado y Vitis en su PC para mostrar el código.
- [ ] Lucas: probar la demo completa una vez (aplausos, luz, récord).
- [ ] Revisar en las slides que todo se lee bien (Presentar en pantalla completa).
- [ ] Grabar cada parte por separado, unir y agregar textos con el nombre de cada parte.
