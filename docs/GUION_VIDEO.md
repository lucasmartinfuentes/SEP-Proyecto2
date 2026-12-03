# Guion del video · Flappy por voz · Grupo 9

Duración objetivo: **10 a 12 min** (mínimo 5, máximo 15: sobre 15 se evalúa con nota mínima).
Reglas: **sin personas en cámara**, solo pantalla del PC y la Zybo en primer plano. Editado
(OBS para grabar, VSDC/Clipchamp para unir) con **textos en pantalla** que nombren cada parte.

Rúbrica del video: implementación (3 pts con 3 AO + 4 AC), **originalidad 1 pt** (la SD,
diciendo de dónde se aprendió), coherencia 0,5 (las 4 partes y los tiempos), calidad 0,5.

---

## Parte 1 · Descripción general con el diagrama (2–4 min)

**Mostrar:** 1 a 3 slides con `docs/diagrama_final.png` (si se ve chico, una slide para la
PL y otra para el PS).

**Decir:**
1. Qué es el juego: Flappy Bird que se controla aplaudiendo; inclinar la placa cambia la
   velocidad; apagar la luz pasa a modo noche; música con un IP propio; récord en la SD.
2. Las dos mitades: la **PL** (Vivado) tiene los periféricos de hardware y el **PS** (ARM, en
   C) tiene la lógica del juego. Se comunican por el bus **AXI** y por **3 interrupciones**.
3. Recorrer el diagrama de izquierda a derecha, nombrando el dato de cada flecha:
   pantalla (RGB565 por SPI), ADC (10 bits por SPI), sensores I2C, aviso de luz (1 bit),
   timers 30 y 200 Hz, Concat → 3 interrupciones al GIC, `axi_musica` → PWM al buzzer.
4. **Qué es propio y qué no** (la rúbrica lo pide explícito): mostrar la cursiva de cada
   bloque. Propios: `axi_musica`, la lógica del juego, la máquina de estados, `musica.c`,
   `record_sd.c`, la conexión de timers + GPIO de luz + Concat. Tomados: SPI/IIC/drivers
   de la plantilla (Lab 10, AY10, AY11), patrón de interrupciones (Lab 7, proyecto Snake),
   librería `xilffs` de Xilinx para la SD.

## Parte 2 · Checklist de actividades (30 s)

**Mostrar:** una slide con la lista de las 10 y un ✓ o ✗:

| | |
| :--- | :--- |
| ✓ AO1 pantalla + 3 sensores + registros | ✓ AC1 máquina de estados |
| ✓ AO2 2 timers + interrupción de luz | ✓ AC2 structs, punteros, macros |
| ✓ AO3 IP propio configurado por UART | ✗ AC3 · ✗ AC4 · ✗ AC5 |
| ✓ AC6 música | ✓ AC7 microSD (originalidad) |

**Decir:** "Logramos las 3 obligatorias y 4 complementarias."

## Parte 3 · Vivado y Vitis, actividad por actividad (5–7 min)

Para cada una: mostrar **dónde está** y explicar en 1–2 frases.

| Actividad | Mostrar | Decir |
| :--- | :--- | :--- |
| Block design | Vivado → *Open Block Design* (`DEMO`) | "Estos son todos los bloques del diagrama"; señalar timers, GPIO luz, Concat, `axi_musica`, ILA |
| AO3 (hardware) | `ip_repo/axi_musica_1.0/hdl/axi_musica_v1_0_S00_AXI.vhd`, la parte *user logic* | 4 registros; un contador que cuenta hasta PERIODO = una onda; el volumen decide cuánto rato está en '1' |
| AO3 (validación) | Simulación del testbench (`scripts/sim_axi_musica.bat` o la forma de onda) | El testbench hace de procesador: escribe los registros y mide 12/100 y 1/100 ciclos en alto |
| AO3 (software) | `musica.c`: `musica_init` (lee el ID) y `musica_pedir_config_uart(Musica *m)` | Función con puntero; pide volumen y tempo por la consola con 5 s de espera |
| AO2 | `main.c`: `init_timers`, `init_interrupciones`, `handler_timers`, `handler_luz` | 2 timers en Vivado → interrupciones 61 y 62; el sensor de luz → 63. Los handlers solo levantan banderas |
| AO1 | `main.c`: `opt3001_configurar` y `dibujar_diagnostico` | Se escriben 3 registros del OPT3001 (config y 2 límites) y se leen de vuelta |
| AC1 | `switch (juego.estado)` en `main` | 3 estados: menú, juego, fin |
| AC2 | structs `Juego`, `Tubo`, `Sensores`, `Musica` | Arreglo de tubos, funciones que reciben punteros, macros |
| AC6 | `musica.c`: arreglo `canciones` y `musica_tick` | El IP solo toca una nota; el C decide la melodía 30 veces por segundo |
| AC7 | `record_sd.c` | `f_mount`, `f_open`, `f_read`/`f_write` de la librería `xilffs` (FatFs). **Originalidad:** no se vio en el curso; se aprendió del ejemplo `xilffs_polled_example.c` de Xilinx |
| ILA (resultados) | Captura del ILA (`docs/informe/figuras/ila_axi_musica.png`) | Escritura del procesador al IP en 3 ciclos, con el juego corriendo |

## Parte 4 · Demo en la Zybo (1–3 min)

Cámara a la placa + la consola del PC en un costado.

1. **Encender** → consola: registros del OPT3001, luz medida, "SD ok", "Record: N".
   Contestar volumen y tempo (AO3).
2. **Menú:** suena la melodía (AC6). Zoom a los valores de abajo: `Int/s T0:30 T1:200`
   (AO2) y `R1 R2 R3` (AO1).
3. **Inclinar la placa:** cambia `Vel` (acelerómetro).
4. **Tapar el sensor de luz:** pasa a NOCHE (interrupción de luz).
5. Esperar que termine la melodía y **aplaudir:** parte el juego (AC1). Jugar unos tubos
   (bip en cada punto).
6. **Chocar:** GAME OVER y melodía de fin. Batir el récord.
7. **Apagar y prender:** el récord sigue (AC7).

---

## Antes de grabar

- [ ] Probar la demo completa una vez (aplausos, luz, récord).
- [ ] Captura de Vitis con breakpoint en `handler_luz` (también va al informe).
- [ ] Slides: diagrama + checklist.
- [ ] Grabar por partes y unir.
