# Proyecto 2 · IEE2463 SEP

Proyecto final del curso Sistemas Electrónicos Programables (PUC, 2026-2), sobre una
Zybo Z7-10 con la BoosterPack BOOSTXL-EDUMKII.

**Idea:** un juego tipo Flappy Bird controlado por sonido. El personaje sube cuando el
micrófono detecta un aplauso o un soplido; la inclinación de la placa (acelerómetro)
cambia la velocidad y tapar el sensor de luz activa un modo noche. El buzzer toca música
generada por un IP Core propio.

## Estado (2-dic-2026)

| Parte | Estado |
| :--- | :--- |
| Vivado | Hardware final: `axi_musica` + VIO + System ILA, sin `BUZZER_0`. WNS +1,300 ns; 26,4 % LUT, 18,0 % FF, 5 % BRAM; 1,566 W |
| IP `axi_musica` | Testbench `sim/tb_axi_musica.vhd`: 5 de 5 pruebas OK (`scripts/sim_axi_musica.bat`) |
| Vitis | Plataforma con `xilffs` (SD). Compila sin warnings |
| Placa | AO1, AO2, AO3, AC6, AC7 y el ILA probados en la Zybo. AC3 y el arreglo de aplausos falsos compilan pero no se han probado |
| Boot | `boot/BOOT.bin` generado; falta grabarlo (`boot/grabar_qspi.bat`) |
| Diagrama final | `docs/diagrama_final.drawio` y `.png` |
| Informe | `docs/informe/informe.tex`: buscar `\pend` (lo que falta) |

## Actividades del enunciado

| Actividad | Implementación | Estado |
| :--- | :--- | :--- |
| AO1 · LCD + 3 sensores + 2 registros | Juego en el LCD; mic, acelerómetro y luz; regs 0x01/0x02/0x03 del OPT3001 escritos y leídos de vuelta | Probado |
| AO2 · 2 timers + interrupción de luz | Timer 0 a 30 Hz, Timer 1 a 200 Hz (medidos 30 y 200 exactos), INT del OPT3001 | Probado |
| AO3 · IP por UART | `axi_musica` + `musica_pedir_config_uart(Musica *m)`, espera 5 s una tecla | Probado |
| AC1 · Máquina de estados | Menú → juego → fin | Probado |
| AC2 · structs, punteros, macros | `Juego`, `Tubo[]`, `Sensores`, `Musica`, funciones con punteros | Listo |
| AC3 · joystick + temperatura | Joystick cambia la dificultad; con 2 °C más el hueco baja de 40 a 30 px | **Sin probar** |
| AC4 · Boot QSPI | `boot/BOOT.bin` (FSBL + bit + elf) | **Falta grabar y probar** |
| AC5 · ILA y VIO | ILA capturado (escritura a PERIODO, 3 ciclos). VIO | **Falta probar el VIO** |
| AC6 · Música | Melodía en menú y fin, bip por punto; el mic se ignora mientras suena | **Falta probar con sonido** |
| AC7 · SD | `record.txt` en la microSD (FAT32) | Lee y guarda; **falta probar apagar y prender** |

## Checklist con la placa (necesita manos y oídos)

1. Cargar desde Vitis y escuchar: el menú toca una vez y se calla. Aplaudir: ¿parte el juego?
   ¿Hay aplausos falsos con el bip? (consola: líneas `Aleteo`).
2. Calibrar: `MIC_UMBRAL` con aplausos, `ACEL_REPOSO`/`ACEL_UMBRAL` con la placa plana e
   inclinada, `JOY_CENTRO` con el joystick suelto (consola: `joy=`).
3. AC3: mover el joystick en el menú (cambia FACIL/NORMAL/DIFICIL); calentar el TMP006 con
   el dedo durante la partida (temperatura en rojo, huecos más chicos).
4. AC7: batir el récord, apagar y prender: el récord se mantiene.
5. AC5: en Vivado, Hardware Manager con el juego corriendo: VIO `probe_out0 = 1` silencia;
   leer `nota_actual` (cambia con cada nota). Captura para el informe.
6. Debug: captura de Vitis con breakpoint en `handler_luz` (pila y variables).
7. AC4: `boot/grabar_qspi.bat`, apagar, JP5 en QSPI, encender sin PC.
8. Grabar el video (5–15 min, sin personas).

## Cómo trabajar

Requisitos: Vivado/Vitis **2020.1** (versión del curso), board files de Digilent y los
drivers del cable (guía en `docs/instalar_vivado_2020.1.md`; los drivers se instalan con
`docs/instalar_cable_drivers.bat` como administrador).

Clonar en una ruta corta y fuera de OneDrive (OneDrive bloquea archivos durante la
compilación y Windows limita las rutas a 260 caracteres), por ejemplo
`C:\SEP\proyecto2`:

```bat
git clone https://github.com/lucasmartinfuentes/SEP-Proyecto2.git C:\SEP\proyecto2
```

Los `.bat` de la raíz se usan con doble clic y buscan Xilinx en `C:\`, `D:\` o `E:\`.

### Solo código C (sin abrir Vivado)

1. Doble clic en **`crear_vitis.bat`**: crea `vitis\` desde `hw\P2_SEP.xsa` y compila.
2. Abrir Vitis 2020.1 con el workspace `<repo>\vitis`.
3. Programar: clic derecho en `P2_app` → *Run As → Launch Hardware*. Consola serial en
   el COM de la Zybo a 115200 8N1.

El código se edita en `vitis_src\` (es lo que se versiona). Lo editado dentro de Vitis
(`vitis\P2_app\src`) se copia de vuelta a `vitis_src\` antes de hacer commit.

### Cambios de hardware (Vivado, por GUI)

1. Doble clic en **`abrir_vivado.bat`** (abre `vivado\P2_SEP.xpr`; no cerrar la
   ventana negra, es la consola de Vivado).
2. Editar el block design, constraints o IP con la GUI.
3. *Generate Bitstream*.
4. *File → Export → Export Hardware* → *Include bitstream* → guardar como
   **`hw\P2_SEP.xsa`** (reemplazar).
5. Commit de `vivado\` (solo se versionan las fuentes: `.xpr`, `.bd`, wrapper, `.xci`,
   VHDL) y de `hw\P2_SEP.xsa`.
6. En Vitis, actualizar la plataforma con el `.xsa` nuevo (clic derecho en `P2_plat` →
   *Update Hardware Specification*) o borrar `vitis\` y correr `crear_vitis.bat`.

La primera vez que se abre el proyecto en otro PC, Vivado regenera los productos del
block design al compilar (los archivos generados no se versionan).

### Regenerar desde cero (respaldo)

Si `vivado\` se rompe: borrar la carpeta y hacer doble clic en `regenerar_vivado.bat`.
Recrea el proyecto desde la plantilla con `scripts\01_crear_proyecto.tcl` y
`scripts\02_hw_avance.tcl`, compila y exporta `hw\P2_SEP.xsa`. **Descarta los cambios
hechos por GUI** que no estén también en `02_hw_avance.tcl`.

## Estructura

| Ruta | Contenido |
| :--- | :--- |
| `vivado/P2_SEP.xpr` | Proyecto de Vivado (se abre con la GUI) |
| `hw/P2_SEP.xsa` | Hardware exportado con bitstream; es lo que usa Vitis |
| `vitis_src/` | Código C: drivers de la plantilla (LCD, ADC, I2C, Delay) y `main.c` |
| `constraints/` | `.xdc` de la plantilla + pin U15 (INT del OPT3001) + reloj de 125 MHz |
| `ip_repo/` | IP Cores propios (por ahora la base `BUZZER_1.0`) |
| `plantilla/` | `Proyecto_Base_Booster_2025` oficial (repo PROY02). No se edita |
| `scripts/` | Tcl de respaldo: crear proyecto (01, 02), compilar (03), Vitis (04) |
| `*.bat` | Accesos de doble clic: abrir Vivado, crear Vitis, regenerar desde cero |
| `docs/` | Guías de instalación |
| `CONTEXT.md` | Contexto completo del curso y del proyecto para usar con una IA |

## Hardware

| Bloque | Base | IRQ (GIC) | Uso |
| :--- | :--- | :--- | :--- |
| `axi_timer_0` | `0x4280_0000` | 61 | Tick del juego |
| `axi_timer_1` | `0x4281_0000` | 62 | Muestreo del ADC |
| `axi_gpio_luz` | `0x4121_0000` | 63 | INT del OPT3001 (pin U15) |
| `axi_quad_spi_0` | plantilla | – | Pantalla |
| `axi_quad_spi_1` | plantilla | – | ADC: joystick, acelerómetro, micrófono |
| `axi_iic_0` | plantilla | – | TMP006 (0x40) y OPT3001 (0x44) |
| `BUZZER_0` | plantilla | – | Módulo RTL sin AXI (botones de la Booster → tono y volumen), reloj de 125 MHz |

Reloj de los periféricos AXI: 100 MHz (FCLK0). CPU: 667 MHz. En C se usan las macros de
`xparameters.h` (`XPAR_FABRIC_..._INTR`), no los números.

## Notas

- La plantilla de Vitis no compilaba en 2020.1. Se corrigieron dos archivos:
  `LCD_GUI.h` (declaración duplicada del arreglo `intro`) y `Delay.c` (`<unistd.h>`
  chocaba con `sleep.h`).
- El `.xdc` de la plantilla no restringía el reloj de 125 MHz (`create_clock` comentado
  y con otro nombre de puerto), así que el `BUZZER` quedaba sin análisis de timing. Se
  agregó el `create_clock`.
- Advertencias que quedan y son de la plantilla: CKLD-2 (el reloj de 125 MHz no pasa por
  un buffer global), BUFC-1 (entradas del SPI del ADC sin uso) y TIMING-18 (pines sin
  input/output delay). No afectan el funcionamiento.
- `read_opt()` de `I2C.c` reescribe la configuración del OPT3001 en cada lectura; por
  eso `main.c` usa sus propias funciones de lectura/escritura de registros.
- Los botones de la Booster están conectados al módulo `BUZZER`, no al procesador. Para
  leerlos desde C hay que pasarlos a un AXI GPIO o al IP de música.
