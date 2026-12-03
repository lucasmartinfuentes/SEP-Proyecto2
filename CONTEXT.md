# CONTEXT.md — Proyecto 2 IEE2463 SEP · Grupo 9 · "Flappy por voz"

Contexto para un asistente de IA (lo usa el chat de cada integrante). Describe el curso,
las reglas de evaluación, el hardware y el código **tal como están hoy**, lo que se midió
en la placa, lo que falta, las decisiones tomadas y las preferencias del grupo. Si una
respuesta de la IA contradice este archivo, **este archivo manda**. Actualizado: 2-dic-2026.

Integrantes: Lucas Martin y Daniel Haddad (repo: github.com/lucasmartinfuentes/SEP-Proyecto2,
clonado en `C:\SEP\proyecto2`, fuera de OneDrive). El README.md es la versión corta para
los integrantes; este archivo es la versión completa para la IA.

---

## 0. Reglas para el asistente (leer antes de proponer nada)

### 0.1 Alcance: solo 7 actividades, nada extra

- El grupo decidió hacer **solo 7 actividades: AO1, AO2, AO3, AC1, AC2, AC6, AC7**.
  **AC3, AC4 y AC5 NO se hacen** (en el informe aparecen al 0 % con su motivo; el profesor
  descuenta si una actividad no aparece listada).
- **No proponer ni agregar funcionalidades extra** (otros periféricos, boot QSPI, VIO,
  dificultades, menús nuevos, etc.). Si algo no es necesario para esas 7 actividades o
  para el informe, no se hace.
- El System ILA **sí se queda** en el hardware, pero no como actividad: lo exige la
  sección Resultados del informe (2 puntos: "debug de hardware con ILA o VIO simultáneo
  con el procesador").
- Costo asumido: con 3 AO + 4 AC la escala de implementación es 3/4 puntos (video y
  código) y Actividades del informe 1,0/1,5.

### 0.2 Cómo escribir el código

1. **Simple, estilo estudiante, como en los labs y ayudantías.** Se prefiere lo obvio y
   hasta "torpe" si funciona, antes que algo elegante. Nada de patrones avanzados,
   punteros a funciones, máquinas genéricas, macros complicadas, etc.
2. **Comentarios cortos y naturales**, como notas para acordarse ("cuenta hasta periodo y
   vuelve a 0"), no explicaciones largas. Pero **cada función y cada bloque lógico debe
   tener su comentario**: el enunciado pide "comentar en detalle todo código escrito o
   modificado por el grupo" (0,75 pts). Sin tildes ni ñ dentro del código.
3. Idioma: español de Chile (respuestas y comentarios).
4. **Vivado y Vitis 2020.1** obligatorio. Nada de versiones posteriores. ARM Cortex-A9,
   BSP standalone, sin sistema operativo. Interrupciones con `XScuGic` (no `XIntc`).
5. Usar los drivers de la plantilla en `vitis_src/` (LCD, ADC, I2C, Delay). No escribir
   drivers nuevos. No inventar macros `XPAR_*` (salen de `xparameters.h`).
6. Interrupciones cortas: solo banderas `volatile` o lecturas rápidas del ADC. Nada de LCD
   ni I2C dentro de un handler.
7. `xil_printf` no imprime `float`: enteros escalados (`%d.%02d`) y `\r\n`.
8. Mantener los nombres existentes (sección 6). Cambios mínimos: no reescribir lo que ya
   funciona en la placa.

### 0.3 Git y trabajo en pareja

- **`git pull` antes de empezar a editar.** Ya pasó una vez que se subió un merge con
  marcadores de conflicto (`<<<<<<<`) y el repo no compilaba.
- Repartirse archivos distintos para no pisarse.
- **Commits sin la línea `Co-Authored-By`** (regla del grupo).
- No hacer `push` sin que el integrante lo pida.
- El código C se edita en `vitis_src/` (es lo que se versiona) y se copia a
  `vitis/P2_app/src/` para compilar. `vitis/` y `logs/` no se versionan.

### 0.4 Citas e IA

- **En los entregables no se cita la IA** (ni en la bibliografía, ni en comentarios, ni en
  el video): el uso de IA se declara presencialmente en una sesión aparte del curso.
  Excepción ya acordada: el informe final lleva al final un párrafo "Declaración sobre el
  uso de IA" (autorizado por el profesor, que publica en su revista). No agregar más.
- Todo lo demás que venga de otra fuente **se cita**: plantilla, labs, ayudantías,
  proyecto Snake, Xilinx, datasheets, Flappy Bird (sección 4). Sin cita = plagio.
- No ejecutar código de terceros que no se haya revisado.

### 0.5 Placa y buzzer

- **No hacer sonar el buzzer si el integrante no está presente y no lo pidió** (ya
  despertó a alguien de noche). Para pruebas sin supervisión se compila una versión con
  `CTRL = 0` (el IP recibe las notas pero no suena).
- El cable USB debe ser **de datos** (uno de solo carga enciende la placa pero el PC no
  ve el puerto). Con la placa bien conectada, Windows muestra "USB Serial Converter A/B"
  (JTAG) y "USB Serial Port (COMx)" (UART).

### 0.6 Diagrama e informe

- Diagrama: simple y explicable, **una flecha por par de bloques** con el dato encima y el
  formato debajo, colores por actividad, origen de cada bloque en cursiva, y **todos los
  bloques del block design** (el profesor descontó en el Proyecto 1 por diagrama
  incompleto). Archivo: `docs/diagrama_final.drawio`.
- Informe: LaTeX IEEE Access, ≤ 8 páginas, **imitando el estilo del informe del Proyecto 1
  del grupo** (sección 9 de este archivo): lista "Bloque: descripción", "AO1 (100\%): ..."
  separados por `\\`, títulos en negrita con números, conclusiones del tipo "Se esperaba
  que ... Sin embargo ...". Lo pendiente está marcado con `\pend{...}` (rojo).

---

## 0.7 Estado actual (2-dic-2026)

| Actividad | Implementación | Estado en la placa |
| :--- | :--- | :--- |
| AO1 | LCD con el juego; mic (aleteo), acelerómetro (velocidad), luz (modo noche); registros 0x01/0x02/0x03 del OPT3001 escritos y leídos de vuelta | Probado |
| AO2 | Timer 0 a 30 Hz (tick), Timer 1 a 200 Hz (ADC), INT del OPT3001 por `axi_gpio_luz` | Probado: 30 y 200 int/s exactos |
| AO3 | IP `axi_musica` + `musica_pedir_config_uart(Musica *m)` (volumen y tempo, con 5 s de espera) | Probado: ID correcto, consola contestada, escritura vista en el ILA |
| AC1 | MENÚ → JUGANDO → FIN → MENÚ | Probado |
| AC2 | `Juego`, `Pajaro`, `Tubo[3]`, `Sensores`, `Musica`, funciones con punteros, macros | Listo |
| AC6 | Melodía en menú y fin (suenan una vez), bip por punto | Suena (notas medidas con < 0,2 % de error). **Falta probar con sonido que el arreglo de aplausos falsos funciona** |
| AC7 | `record.txt` en la microSD (FAT32) con `xilffs` | Probado: el récord sobrevive a apagar y prender |

Hardware: bitstream con `axi_musica` + System ILA (sin `BUZZER_0`, sin VIO). Informe con
datos reales, diagrama final hecho. Falta: pruebas con sonido, calibración, capturas de
Vitis, completar `\pend`, video, `.zip` y entrega.

### Pendiente concreto

1. Probar con sonido: el menú toca la melodía una vez y se calla; aplaudir debe iniciar el
   juego; el bip no debe causar aleteos falsos (en la consola, líneas `Aleteo: pico=...`).
2. Calibrar en `main.c` las constantes marcadas `CALIBRAR`: `MIC_UMBRAL` (hoy 150),
   `ACEL_REPOSO` (512) y `ACEL_UMBRAL` (60). Ver qué eje del acelerómetro cambia al
   inclinar (`acx` o `acy`).
4. Captura de Vitis con breakpoint en `handler_luz` (pila de llamadas + variables).
5. Completar los `\pend` del informe y compilarlo en Overleaf (≤ 8 páginas).
6. Video (5–15 min) y entrega (sección 2, formato).

### Datos medidos en la placa (usar en informe y conclusiones)

| Qué | Valor |
| :--- | :--- |
| Interrupciones por segundo | Timer 0 = 30, Timer 1 = 200 exactos (medido cerrando el segundo con 200 interrupciones del Timer 1; la hora del PC en la consola confirma 1,0 s) |
| Error encontrado en la medición | Contando "30 ticks" el menú mostraba 72/480: dibujar el diagnóstico tarda ~470 ms y se perdían ticks (solo se procesaban 30 de 72, 42 %). Se corrigió |
| Micrófono en silencio | 510–515 (ADC 10 bits) |
| Aplausos falsos por el buzzer | Con música, pico saturado (511 sobre el reposo) varias veces por segundo |
| Temperatura | 25–27 °C |
| Luz con la pieza oscura | 1,60–3,12 lux |
| Luz con la luz de la pieza prendida | ~9 lux en el sensor: con el límite fijo de 20 lux el juego quedaba siempre en noche. Ahora los límites son relativos a la luz medida al encender |
| OPT3001 leído de vuelta | config 0xC410; de día lím. bajo = mitad de la luz inicial y alto 0xBFFF; de noche bajo 0x0000 y alto = 3/4 de la luz inicial |
| SD | FAT32 (`fs_type` = 3) |
| ILA | Escritura a PERIODO: AWVALID+WVALID en el ciclo 16, AWREADY+WREADY en el 17, BVALID (OKAY) en el 18 → 3 ciclos (30 ns). Dato 0x0004A10A = 303 370 ciclos = Mi4 329,6 Hz. 30 escrituras por segundo |
| Testbench del IP | ID = 0x50320009; volumen 0: 12/100 ciclos en alto; volumen 3: 1/100; EN=0: 0 pulsos en 300 ciclos |
| Notas medidas (mic de webcam, FFT) | Sol (armónico 783,8 Hz vs 784,0), Do5 523,1 vs 523,3, Si4 494,4 vs 493,9, Re5 587,5 vs 587,3 |
| Breakpoint | `handler_luz` ← `XScuGic_InterruptHandler` ← `IRQHandler`, primera interrupción de luz durante el arranque |
| Recursos (diseño final, con ILA) | 4462 LUT (25,4 %), 5983 FF (17,0 %), 3 BRAM (5 %), 0 DSP, 1,564 W, WNS +1,833 ns |
| AC7 tras apagar | Al reconectar la placa (estuvo sin corriente) se leyó `Record: 6` de la SD |

---

## 1. El curso y sus repositorios

- **IEE2463 Sistemas Electrónicos Programables**, Pontificia Universidad Católica de
  Chile, Depto. de Ingeniería Eléctrica, semestre **2026-2**. Profesor 2026-2: Michel
  Rozas. Ayudantes 2026-2: Pablo Uribe (coordinador), José Agustín Milling, Ernesto
  Ferrante, Andrés García. Comunicación oficial por Canvas; dudas como *issue* en el repo
  correspondiente.
- Material en la organización de GitHub **https://github.com/IEE2463-SEP**. La rama
  vigente es **`2026-2`** (es la rama por defecto); `main` es el semestre anterior y no
  se debe usar.
- Proyecto en parejas. Este es el **Proyecto 2**, el proyecto final.

| Tipo | Repositorio | Tema |
| :--- | :--- | :--- |
| Lab | [LAB01-Vivado-Hello-World](https://github.com/IEE2463-SEP/LAB01-Vivado-Hello-World) | Zybo Z7 y primer diseño VHDL |
| Lab | [LAB02-Vivado-Simulation](https://github.com/IEE2463-SEP/LAB02-Vivado-Simulation) | Testbenches |
| Lab | [LAB03-Vivado-IPCore](https://github.com/IEE2463-SEP/LAB03-Vivado-IPCore) | IP Core propio con AXI |
| Lab | [LAB04-AXI-ATG](https://github.com/IEE2463-SEP/LAB04-AXI-ATG) | AXI Traffic Generator |
| Lab | [LAB05-Logic-Debug](https://github.com/IEE2463-SEP/LAB05-Logic-Debug) | ILA y VIO |
| Lab | [LAB06-Microblaze](https://github.com/IEE2463-SEP/LAB06-Microblaze) | MicroBlaze con periféricos AXI |
| Lab | [LAB07-Processor-Interrupts](https://github.com/IEE2463-SEP/LAB07-Processor-Interrupts) | Interrupciones (MicroBlaze + AXI INTC) |
| Lab | [LAB08-Microblaze-Debug](https://github.com/IEE2463-SEP/LAB08-Microblaze-Debug) | Debug de código, JTAG |
| Lab | [LAB09-UART-Multiprocesador](https://github.com/IEE2463-SEP/LAB09-UART-Multiprocesador) | UART PS↔PC, MicroBlaze + PS |
| Lab | [LAB10-Peripherals-Zybo-Booster](https://github.com/IEE2463-SEP/LAB10-Peripherals-Zybo-Booster) | Periféricos de la Booster (proyecto base) |
| Lab | [LAB11-Por-Definir](https://github.com/IEE2463-SEP/LAB11-Por-Definir) | Actividad de avance del Proyecto 2 |
| Ayud. | [AYUD00-Instalacion-Software](https://github.com/IEE2463-SEP/AYUD00-Instalacion-Software) | Instalación Vivado/Vitis 2020.1 |
| Ayud. | [AYUD01-Memoria](https://github.com/IEE2463-SEP/AYUD01-Memoria) | Memoria en VHDL |
| Ayud. | [AYUD02-ALU](https://github.com/IEE2463-SEP/AYUD02-ALU) | ALU, tipos y operadores |
| Ayud. | [AYUD03-Procesador](https://github.com/IEE2463-SEP/AYUD03-Procesador) | Mini procesador en VHDL |
| Ayud. | [AYUD04-ILA-VIO](https://github.com/IEE2463-SEP/AYUD04-ILA-VIO) | ILA y VIO |
| Ayud. | [AYUD05-AXI-RGB](https://github.com/IEE2463-SEP/AYUD05-AXI-RGB) | IP AXI con PWM para LED RGB |
| Ayud. | [AYUD06-XilIn-XilOut](https://github.com/IEE2463-SEP/AYUD06-XilIn-XilOut) | `Xil_In32`/`Xil_Out32` e IP con mapa de registros |
| Ayud. | [AYUD07-AXI-Timer](https://github.com/IEE2463-SEP/AYUD07-AXI-Timer) | AXI Timer: interrupciones y PWM |
| Ayud. | [AYUD08-Boot](https://github.com/IEE2463-SEP/AYUD08-Boot) | Debug en Vitis y boot desde QSPI |
| Ayud. | [AYUD09-UART](https://github.com/IEE2463-SEP/AYUD09-UART) | Consola UART, structs y punteros |
| Ayud. | [AYUD10-I2C-Buzzer](https://github.com/IEE2463-SEP/AYUD10-I2C-Buzzer) | I2C (TMP006, OPT3001) y buzzer |
| Ayud. | [AYUD11-SPI](https://github.com/IEE2463-SEP/AYUD11-SPI) | SPI: pantalla y ADC |
| Proy. | [PROY02](https://github.com/IEE2463-SEP/PROY02) | Enunciado, rúbrica, plantilla de informe, proyecto base, `IMG_LCD_Booster.py` |
| Proy. | [PROY02-Ejemplo](https://github.com/IEE2463-SEP/PROY02-Ejemplo) | Ejemplo Snake (el más parecido a este proyecto) |
| Ref. | [REF-Documentacion](https://github.com/IEE2463-SEP/REF-Documentacion) | Datasheets Booster, ADC, Zybo, Zynq Book, MicroBlaze |
| Ref. | [REF-Lecturas](https://github.com/IEE2463-SEP/REF-Lecturas) | Lecturas del curso (Zynq/AXI, protocolos, CAN, ADC) |
| Ref. | [REF-Programacion-C](https://github.com/IEE2463-SEP/REF-Programacion-C) | Fundamentos de C |
| Ref. | [REF-Programacion-VHDL](https://github.com/IEE2463-SEP/REF-Programacion-VHDL) | Cápsulas de VHDL |

Repositorio del grupo: **https://github.com/lucasmartinfuentes/SEP-Proyecto2**.

---

## 2. Enunciado del Proyecto 2

La idea debe ser **de autoría del grupo**. Se puede basar en otra fuente (o en el
Proyecto 1) siempre que haya un **aporte sustantivo**, y hay que **especificar claramente
cuál fue el aporte y en qué proyecto se basó**. Se puede usar el ARM del PS, MicroBlaze o
ambos. Se puede usar todo el material entregado por el profesor y los ayudantes.

### Actividades obligatorias (AO), necesarias para aprobar

- **AO1:** Usar la **pantalla** de la Booster para mostrar información, figuras o
  imágenes que se **actualicen dinámicamente** y sean coherentes con el proyecto. Usar
  **al menos 3** de: sensor de luz, sensor de temperatura, acelerómetro, micrófono.
  Entender el propósito de los registros internos de los periféricos y **validar el
  funcionamiento modificando al menos dos registros** de algún periférico (pueden ser
  del mismo).
- **AO2:** Al menos **2 interrupciones generadas por timer(s) implementados en Vivado**,
  usadas para leer/escribir periféricos periódicamente. Además, **al menos una
  interrupción del sensor de temperatura o del sensor de luz**.
- **AO3:** Al menos **un IP Core** que interactúe con algún periférico **y** con el
  procesador. Una **función con argumentos de punteros** que inicialice y configure el
  hardware. Los **parámetros de configuración los entrega el usuario desde la consola del
  PC (UART)**.

### Actividades complementarias (AC), necesarias para 7,0

- **AC1:** Máquina de estados asociada al funcionamiento del proyecto.
- **AC2:** Estructuras, arreglos, punteros, funciones y macros en el código.
- **AC3:** 2 periféricos adicionales a los de AO1 (distintos): sensor de luz,
  temperatura, acelerómetro, LED RGB, micrófono, joystick, botones.
- **AC4:** Boot de la Zybo (el código queda cargado sin subirlo en cada encendido).
- **AC5:** VIO **e** ILA para interactuar con algún módulo y validar que la información
  enviada o recibida en una transacción es correcta. **Explicar las diferencias entre VIO
  e ILA.**
- **AC6:** Buzzer tocando música coherente y complementaria al proyecto.
- **AC7 (desafío):** Usar una memoria SD externa y hacer algo con ella.

### Formato de entrega final

- PDF en Canvas, nombre = número de grupo, que contiene **solo**: número de grupo, link
  de OneDrive con los archivos y link de YouTube del video.
- En el OneDrive: (1) informe PDF con el nombre del proyecto; (2) opcional, el video;
  (3) **un `.zip` con los proyectos de Vivado y Vitis exportados**, con toda la
  información de los IP Cores (validar que el compañero lo pueda abrir). `readme.txt`
  opcional.
- Más de 3 archivos, nombres o formato incorrectos, carpeta incorrecta: **−1 punto** en
  la nota final.
- Plazo: 23:59 del día de entrega. Atraso: −0,1 por cada 6 minutos durante las primeras
  2 horas; entre 2 y 12 horas la nota decae cuadráticamente hasta 1,0; pasadas 12 horas,
  nota 1,0. Atrasos se justifican en la Dipre.

---

## 3. Evaluación

### 3.1 Avance (NAP1)

**NAP1 = 0,3 · ND + 0,35 · NAO_a + 0,35 · NAO_b**

- El diagrama (ND) es obligatorio.
- El grupo elige qué 2 AO presenta. Solo una AO se puede reemplazar por 2 AC (no AC1 ni
  AC2); cada AC se evalúa con la rúbrica de AO y se promedian.

Rúbrica del diagrama:

| Nota | Criterio |
| :--- | :--- |
| 4,0–5,0 | Diagrama coherente que cumple parcialmente; actividades y datos entre bloques no identificados |
| 6,0 | Diagrama completo, con la información entre bloques y dónde se cumple cada AO y AC, **hecho a mano** |
| **7,0** | Diagrama completo; **datos escritos sobre las flechas**; **colores** (u otro recurso) que indiquen dónde se cumple **cada AO y AC del proyecto final**; indica **qué corre en Vivado (VHDL) y qué en Vitis (C)**; **hecho en software, prolijo**; con lo visto en clases, labs y ayudantías da certeza de que es realizable |

Rúbrica de cada AO presentada:

| Nota | Criterio |
| :--- | :--- |
| 1,0 | No hizo nada, no trajo la Zybo, o el proyecto lo tiene el compañero ausente |
| 2,0 | Puede explicar cómo implementarlo, pero Vivado está en fase inicial |
| 3,0 | Proyecto a medias que compila pero no hace lo necesario |
| 4,0 | Funciona de forma incompleta; identifica el error con ILA u otro medio y trabaja en resolverlo |
| 5,0 | Funciona, pero no es coherente con el diagrama |
| 6,0 | Funciona y es coherente, pero no puede mostrar los datos: sin periféricos activos, solo en Vivado/Vitis o parcialmente en la Zybo |
| **7,0** | Vivado y Vitis funcionando, coherente con el diagrama, y **demostrado con periféricos (pantalla preferentemente), buzzer, ILA o VIO, en la Zybo Z7** |

### 3.2 Avance semanal (NAPS)

En cada jornada PROG llaman de 3 a 5 grupos al azar. Lo esperado: **PROG05** nada (se
presenta el proyecto), **PROG06 → AC4**, **PROG07 → AC5**, **PROG08 → AC6**.

| Nota | Criterio |
| :--- | :--- |
| 1,0 | Ausente al ser llamado |
| 2,0 | Presente sin avance |
| 3,0 | Código incompleto, sin simulaciones completas |
| 5,0 | Código funcionando demostrado con testbench y simulaciones (y/o VIO e ILA) |
| 7,0 | Lo anterior **y** funcionamiento en la Zybo con switches, botones y/o LEDs |

Si el grupo no fue llamado, NAPS = NAP1. **Nota del avance = promedio(NAP1, NAPS).**

### 3.3 Nota final = Informe 35 % + Video 35 % + Código 30 %

Escala de implementación (se usa en video y en código):

| Puntos | Logro mostrado en la Zybo |
| :--- | :--- |
| 4 | 3 AO + 7 AC |
| 3 | 3 AO + 4–6 AC |
| 2 | 3 AO + 1–3 AC |
| 2 | 2 AO + 6 AC |
| 1 | 2 AO + menos de 6 AC |

**Video** (entre 5 y 15 minutos; sobre 15 se evalúa con nota mínima). Nota = 1 + puntos:
implementación (hasta 4) + **originalidad 1** (una funcionalidad de la Zybo/Zynq **no
vista** en clases, labs o ayudantías, **indicando las referencias de dónde se aprendió**)
+ coherencia 0,5 (tiene las partes y los tiempos, lenguaje claro, no redundante) + calidad
0,5 (editado con OBS/VSDC o similar, textos explicativos, **no muestra personas**, solo la
pantalla del PC y la Zybo en primer plano).

Partes del video:
1. Descripción general con diagrama de bloques en 1–3 slides, **identificando qué
   bloques inventó el grupo y cuáles se tomaron de sitios web, libros, el curso, librerías
   Xilinx u otros** (2–5 min).
2. Lista con checks de cuántas de las 10 actividades se lograron (30 s).
3. En Vivado/Vitis, los bloques y sus conexiones, y **dónde se implementó cada una de las
   10 actividades**; imágenes de simulación post-implementación si aplica (5–10 min).
4. Funcionamiento final en la Zybo/Booster (1–3 min).

**Código.** Nota = 1 + 0,5 (block design con **solo los bloques necesarios**, ordenado,
sin bloques basura ni conexiones innecesarias) + 0,75 (C y VHDL **comentados en
detalle**; indicar en informe y video qué archivos son del grupo) + 0,75 (uso correcto de
punteros, funciones con argumentos de puntero y structs; −0,75 cada 3 errores de
programación) + implementación (hasta 4).

**Informe.** LaTeX, plantilla IEEE Access del repo PROY02 (usar Overleaf), **máximo 8
páginas incluyendo referencias**, formato fijo (no agregar, mezclar ni quitar
secciones). Encabezado: fecha, título, nombres y correos, si autoriza publicar el
proyecto, abstract (máx. 250 palabras), *index terms*. Nota = 1 + puntos:

| Sección | Pts | Contenido |
| :--- | :--- | :--- |
| Arquitectura de Hardware y Software | 1 | Figura clara que resuma el proyecto (PowerPoint/Inkscape) y su explicación |
| Actividades realizadas | 1,5 | Por cada AO/AC: porcentaje, descripción, bloque de la arquitectura donde se implementó y nivel de logro. 3 AO + 7 AC → 1,5 · 3 AO + 4–6 AC → 1,0 · 3 AO + 1–3 AC → 0,5 · ≥2 AO → 0,25 |
| **Resultados** | **3** | 0,75: validar el/los IP Core con ILA, VIO o testbench · 0,75: validar el C con **debug, capturando una interrupción** · **2,0: debug de hardware con VIO o ILA de forma simultánea a la ejecución del código en el procesador** |
| Resultados de implementación | 0,1 | Máximo 2 párrafos: principales problemas, cuáles se resolvieron |
| Conclusiones | 0,2 | **Cuantitativas, con datos** ("se esperaban X datos en Y ciclos, llegaron A en B porque..."); no son un resumen |
| Trabajos futuros | 0,2 | Desafíos técnicos concretos para una siguiente versión |

Los 2 puntos de "ILA/VIO simultáneo con el procesador" son la parte más cara del informe;
se cubren con la captura del ILA ya hecha (sección 0.7).

---

## 4. Integridad académica: qué hay que citar (el curso es estricto)

El enunciado dice que **no está prohibido** usar código de internet, ChatGPT, ayudantías,
laboratorios, clases ni otra fuente, **pero cualquier código, archivo, idea de proyecto,
proyecto de Vivado u otro elemento obtenido de otra fuente debe estar debidamente
referenciado**. Lo que no tenga referencia se asume de autoría propia; si después se
encuentra en internet sin referencia, **se considera plagio**. Rigen el Código de Honor UC
y el Código de Ética IEEE.

Lista de fuentes que este proyecto ya usa o probablemente usará, y que **deben aparecer
citadas** en el informe (sección Referencias) y en el video (slide del diagrama, bloques
"no inventados por el grupo"):

| Elemento | Fuente a citar |
| :--- | :--- |
| Idea base del juego | *Flappy Bird*, Dong Nguyen (.GEARS Studios), 2013. El aporte del grupo: control por micrófono, acelerómetro y luz, música por IP propio |
| Proyecto de Vivado base (LCD, ADC, I2C, BUZZER, constraints) | `Proyecto_Base_Booster_2025`, repo PROY02 / LAB10 del curso |
| Drivers C `LCD_SPI`, `LCD_Driver`, `LCD_GUI`, fuentes `font*.c` | Plantilla del curso (AYUD11 / PROY02); `LCD_GUI.h` indica que deriva de un driver de Waveshare, citarlo también |
| `ADC.c/h`, `I2C.c/h`, `Delay.c/h` | Plantilla del curso (LAB10, AYUD10) |
| `BUZZER.vhd` | Plantilla del curso (AYUD10 / PROY02) |
| Patrón de interrupciones del AXI Timer (`XTmrCtr_SetHandler`, opciones) | AYUD07 (`Timer_Ints.c`, basado en ejemplos de Xilinx) |
| `XScuGic` + 2 AXI Timer + `axi_gpio_luz`, umbrales del OPT3001 | Ejemplo Snake, repo PROY02-Ejemplo |
| IP de música (si se basa en `axi_musica` / `Cancion.vhd`) | Ejemplo Snake, repo PROY02-Ejemplo |
| Script de imágenes `IMG_LCD_Booster.py` | Repo PROY02 |
| Plantilla AXI4-Lite generada por Vivado (`slv_reg0..3`) | Xilinx, *Create and Package New IP* (LAB03) |
| Ejemplos de drivers Xilinx usados (p. ej. `xtmrctr_intr_example.c`, `xscugic_example`, `xilffs_polled_example.c`) | Xilinx embeddedsw, versión del BSP 2020.1 |
| Datasheets (OPT3001, TMP006, ADC, Booster) | Texas Instruments y documentación del curso (REF-Documentacion) |
| Código o texto generado con IA | **No se cita en los entregables**: se declara presencialmente (regla 0.4). Solo existe el párrafo de declaración al final del informe |

Además:

- Las **correcciones del grupo a la plantilla** (ver sección 12) son modificaciones
  propias y se declaran como tales.
- **Comentar en detalle** y **listar en el informe y en el video** qué archivos fueron
  escritos o modificados por el grupo: hoy `vitis_src/main.c`, `vitis_src/LCD_GUI.h`
  (corrección), `vitis_src/Delay.c` (corrección), `scripts/*.tcl`,
  `constraints/Zybo-Z7-Master.xdc` (pin U15) y el futuro IP de música.
- Para el **punto de originalidad** hay que usar algo **no visto** y **citar de dónde se
  aprendió** (app note, documentación de Xilinx, tutorial). Sin referencia no cuenta.

---


---

## 5. Hardware actual (Vivado, block design `DEMO` del proyecto `P2_SEP`)

Placas: Zybo Z7-10 (`xc7z010clg400-1`) + BoosterPack BOOSTXL-EDUMKII sobre la tarjeta
adaptadora del curso. Reloj de los periféricos AXI: **100 MHz** (FCLK0). CPU 667 MHz.

| Bloque | Dirección base | IRQ (GIC) | Qué hace | Origen |
| :--- | :--- | :--- | :--- | :--- |
| `processing_system7_0` | – | recibe IRQ_F2P[2:0] | ARM, UART1, SD0, DDR | Plantilla |
| `ps7_0_axi_periph` (AXI Interconnect) | – | – | conecta M_AXI_GP0 con todos los esclavos | Plantilla + automation |
| `rst_ps7_0_50M` (Processor System Reset) | – | – | reset de la PL (el nombre dice 50M pero el reloj es 100 MHz) | Plantilla |
| `axi_quad_spi_0` | plantilla | – | pantalla LCD (MOSI, SCLK, CS) | Plantilla (Lab 10) |
| `axi_gpio_0` | plantilla | – | RS y RST de la pantalla | Plantilla |
| `axi_quad_spi_1` | plantilla | – | ADC: micrófono, acelerómetro (y joystick, no usado) | Plantilla (Lab 10) |
| `axi_iic_0` | plantilla | – | I2C 100 kHz: TMP006 (0x40) y OPT3001 (0x44) | Plantilla (AY10) |
| `axi_timer_0` | `0x4280_0000` | 61 | tick del juego, 30 Hz | Grupo (Lab 7 / AY7) |
| `axi_timer_1` | `0x4281_0000` | 62 | muestreo del ADC, 200 Hz | Grupo (Lab 7 / AY7) |
| `axi_gpio_luz` | `0x4121_0000` | 63 | INT del OPT3001, pin U15, interrupción por flanco | Grupo (idea del proyecto Snake) |
| `xlconcat_0` | – | – | junta las 3 interrupciones en IRQ_F2P | Grupo (Snake) |
| `axi_musica_0` | `0x43C0_0000` | – | IP propio, PWM del buzzer, pin T14 | Grupo |
| `system_ila_0` | – | – | monitorea S00_AXI de `axi_musica_0` (1024 muestras) | Xilinx (Lab 5 / AY4) |

Pines (`constraints/Zybo-Z7-Master.xdc`): BUZZER_PWM T14 (JD1), INT de luz U15 (JD),
I2C V17/V18, SPI del ADC en JC, pantalla en JE. Las líneas de `clk` (K17), `BTN0/BTN1/
BTN_JY` y `LEDS` quedaron comentadas al sacar `BUZZER_0`.

En C se usan las macros de `xparameters.h`: `XPAR_AXI_MUSICA_0_S00_AXI_BASEADDR`,
`XPAR_FABRIC_AXI_TIMER_0_INTERRUPT_INTR`, etc. (no escribir los números a mano).

### 5.1 IP `axi_musica` (VHDL en `ip_repo/axi_musica_1.0/hdl/`)

Generado con *Create and Package New IP* (AXI4-Lite, 4 registros, VHDL), como en LAB03.
El grupo editó solo:
- `axi_musica_v1_0.vhd`: un puerto de usuario (`BUZZER_PWM` out) pasado al módulo
  interno. (Hubo dos puertos más para un VIO, `vio_mute` y `nota_actual`; se sacaron junto
  con el VIO porque una entrada sin conectar hacía fallar la implementación.)
- `axi_musica_v1_0_S00_AXI.vhd`: lectura del registro 3 = constante `ID_IP` (solo lectura,
  patrón AY6) y la lógica de usuario:

```vhdl
en      <= slv_reg0(0);
periodo <= unsigned(slv_reg1(19 downto 0));
volumen <= slv_reg2(1 downto 0);
sonando <= '1' when (en = '1') and (periodo /= 0) else '0';
-- contador 0..periodo-1; en silencio se queda en 0 (la nota siguiente parte limpia)
-- alto = periodo >> (3 + volumen): duty 12,5 %, 6,25 %, 3,1 %, 1,6 % (se bajo: sonaba muy fuerte)
BUZZER_PWM <= '1' when (sonando = '1') and (contador < alto) else '0';
```

| Offset | Registro | Uso |
| :--- | :--- | :--- |
| 0x00 | CTRL | bit 0 = EN |
| 0x04 | PERIODO | ciclos de 100 MHz por onda (20 bits; 0 = silencio). f = 100e6 / PERIODO |
| 0x08 | VOLUMEN | 0 fuerte … 3 suave |
| 0x0C | ID | 0x50320009 (solo lectura) |

- Testbench: `sim/tb_axi_musica.vhd` (procedimientos de escritura/lectura AXI como
  `Xil_Out32`/`Xil_In32`, mide ciclos en alto). Correr con `scripts/sim_axi_musica.bat`.
- Re-empaquetar si se cambia el VHDL: en Vivado *IP Catalog → axi_musica → Edit in IP
  Packager → Merge changes → Re-Package IP*, después *Upgrade IP* en el block design.
- El `Makefile` del driver (`drivers/axi_musica_v1_0/src/Makefile`) está **corregido a
  mano** (usa `$(wildcard ...)`): el que genera Vivado 2020.1 no compila el BSP en Windows.
  Si se regenera el IP desde el asistente, volver a corregirlo.

---

## 6. Código del grupo (`vitis_src/`)

Archivos del grupo: `main.c`, `musica.c/.h`, `record_sd.c/.h`. Modificados de la
plantilla: `LCD_GUI.h` y `Delay.c` (sección 12). El resto (`LCD_*`, `ADC`, `I2C`,
`Delay`, fuentes) es de la plantilla y **no se toca**.

### 6.1 `main.c` (≈900 líneas)

- Estructuras: `Pajaro {y, y_ant, vel}`, `Tubo {x, x_ant, hueco_y, contado}`,
  `Sensores {mic, acx, acy, acz, temp, luz_raw}`, `Juego {estado, pajaro, tubos[3],
  puntaje, record, modo_noche, redibujar, ticks_estado}`, `enum EstadoJuego`.
- Globales `volatile`: `bandera_tick_juego`, `bandera_evento_luz`, `bandera_segundo`,
  `cuenta_int_t0/t1`, `int_por_seg_t0/t1`, `mic_pico`, `sensores`. Además `juego`,
  `musica`. Sin `static` ni `const`: se prefirió lo simple.
- Constantes importantes: `FREC_JUEGO_HZ 30`, `FREC_SENSORES_HZ 200`, `CARGA_TIMER(hz)`,
  `OPT_CONFIG 0xC410` (límites `luz_bajo`/`luz_alto` calculados al encender con
  `opt3001_codificar`), `HUECO_ALTO 52`, `VELOCIDAD_TUBOS 1`, `GRAVEDAD 1` cada
  `TICKS_GRAVEDAD 2`, `IMPULSO_ALETEO -4`, `VEL_CAIDA_MAX 3` (juego fácil para la demo),
  `MIC_UMBRAL 150`, `ALETEO_BLOQUEO 6`, `ESPERA_GAME_OVER_TICKS 45`, `ACEL_REPOSO 512`,
  `ACEL_UMBRAL 60`.
- Arranque (`main`): `init_perifericos` → `init_gpio_luz` → `init_timers` →
  `init_interrupciones` (XScuGic, IDs 61/62/63) → "despertar" el I2C (una lectura a cada
  dirección 0x08–0x77) + hasta 3 intentos de `opt3001_configurar` → `calibrar_mic` (64
  muestras) → `record_iniciar` + `record_leer` → `musica_init` + `musica_pedir_config_uart`
  → menú → arrancar timers.
- Handlers: `handler_timers` (Timer 0: bandera de tick; Timer 1: `leer_sensores_adc` +
  cierra cada segundo con 200 interrupciones del Timer 1), `handler_luz` (bandera).
- Ciclo principal: evento de luz → `manejar_evento_luz` (alterna día/noche y la ventana del
  OPT3001). En cada tick: `musica_tick`, imprime int/s, cada 10 ticks lee luz y
  temperatura por I2C, y `switch (juego.estado)`:
  - MENU: melodía `CANCION_MENU` (suena una vez), cada 10 ticks `dibujar_diagnostico`
    + línea por UART; un aplauso → `juego_reiniciar` → JUGANDO.
  - JUGANDO: sin melodía (la del menú ya terminó), `juego_actualizar`, bip si sube el puntaje,
    choque → guarda récord en SD si se batió → GAME_OVER.
  - GAME_OVER: melodía de fin; tras 1,5 s un aplauso vuelve al MENÚ.
- `detectar_aleteo`: toma el pico del mic desde el último tick; **si `musica_ocupada()` es
  1 lo ignora** (el mic escucha al buzzer); si pasa `MIC_UMBRAL`, aleteo y bloqueo de 6
  ticks.
- Dibujo incremental (el LCD por SPI es lento): solo se repintan las franjas de los tubos
  que se movieron, el pájaro y el HUD si cambió. `redibujar = 1` repinta todo.
- Menú (evidencia de AO1/AO2 en pantalla): X/Y del acelerómetro, Z y velocidad, mic, luz,
  temperatura y modo, `Int/s T0 T1`, `R1 R2` y `R3 IntLuz` (registros leídos de vuelta y
  cuántas interrupciones de luz llegaron).

### 6.2 `musica.c/.h` (AO3 + AC6)

- `typedef struct { u32 base; u8 volumen, tempo, cancion, nota, cuenta, bip, silencio; } Musica;`
- `musica_init(Musica *m, u32 base)`: lee el ID (si no es 0x50320009, error), escribe
  volumen y `CTRL = 1`.
- `musica_pedir_config_uart(Musica *m)`: "apretar una tecla (5 s)"; si llega, pide
  volumen 0–3 y tempo 2–9 (ticks por nota) con `leer_numero`
  (una cifra, valida el rango, si no usa el valor por defecto). Usa
  `XUartPs_IsReceiveData(STDIN_BASEADDRESS)` + `inbyte()` (estilo AY9) para no bloquear.
- `canciones[2][16]` con períodos a 100 MHz (`DO4 382219` … `SOL5 127553`, `SIL 0`):
  menú y fin. **Cada canción suena una vez** y queda en silencio.
- `musica_tick` (30 Hz): bip (SOL5 por 2 ticks) o la nota actual; avanza cada `tempo`
  ticks; escribe PERIODO; cuenta los ticks de silencio.
- `musica_ocupada`: 1 si suena o se calló hace menos de 3 ticks.

### 6.3 `record_sd.c/.h` (AC7, originalidad)

- Basado en `xilffs_polled_example.c` de Xilinx (FatFs de ChaN). En el BSP del
  `standalone_domain` está habilitada la librería `xilffs` (`scripts/04_vitis.tcl` lo
  hace con `bsp setlib -name xilffs`).
- `record_iniciar` (`f_mount "0:/"`, imprime el tipo de FAT), `record_leer(u32 *)`
  (`f_open/f_read` de `record.txt`, si no existe → 0), `record_guardar(u32)`
  (`FA_CREATE_ALWAYS`, `sprintf`, `f_write`). Sin tarjeta, el juego sigue.

---

## 7. Software disponible (drivers de la plantilla, en `vitis_src/`)

Origen: `Proyecto_Base_Booster_2025` (PROY02), AYUD10 y AYUD11. **No son del grupo.**

```c
/* ADC.h  -- axi_quad_spi_1. Cada read hace 2 transferencias SPI y devuelve 10 bits */
int init_adc(XSpi *SpiInstancePtr, u16 SpiDeviceId); /* init_adc(&SpiInstance1, SPI_DEVICE_ID_1) */
int read_joyx(); int read_joyy();
int read_acx();  int read_acy();  int read_acz();
int read_POT1(); int read_POT2(); int read_MIC();
/* Implementacion tipica (ADC.c): */
int read_MIC(){
    u8 WriteBuffer[2] = { 0x28, 0x28 };   /* palabra de control = canal del ADC */
    u8 ReadBuffer[2]  = { 0x28, 0x28 };
    u16 MIC;
    for (int i = 0; i < 2; i++) {         /* 1a transferencia elige canal, 2a lee */
        XSpi_Transfer(&SpiInstance1, WriteBuffer, ReadBuffer, 2);
        MIC = (ReadBuffer[0] + ReadBuffer[1] * 256) / 4;
    }
    return MIC;
}

/* I2C.h  -- axi_iic_0 */
#define TMP_ADDR 0x40
#define OPT_ADDR 0x44
int init_IIC();     /* inicializa XIic y configura el TMP006 */
int read_tmp();     /* registro 0x01 del TMP006 / 128 = grados C enteros */
int read_opt();     /* OJO: escribe config 0xC410 en CADA llamada y devuelve el registro
                       0x00 crudo (E[15:12] R[11:0]), no lux */
extern XIic iic;    /* definido en I2C.c: XIic_Send/XIic_Recv(iic.BaseAddress, ...) */

/* LCD (LCD_SPI.h, LCD_Driver.h, LCD_GUI.h)  -- axi_quad_spi_0 + axi_gpio_0 */
int  XSpi_Init(XSpi *SpiPtr, u16 SpiDeviceId);           /* XSpi_Init(&SpiInstance, SPI_DEVICE_ID) */
void LCD_Init(LCD_SCAN_DIR Lcd_ScanDir);                 /* LCD_Init(SCAN_DIR_DFT) */
void LCD_Clear(COLOR Color);
void LCD_SetArealColor(POINT X0, POINT Y0, POINT X1, POINT Y1, COLOR Color);
void GUI_DrawPoint(POINT X, POINT Y, COLOR C, DOT_PIXEL Dot, DOT_STYLE Fill);
void GUI_DrawLine(POINT X0, POINT Y0, POINT X1, POINT Y1, COLOR C, LINE_STYLE S, DOT_PIXEL Dot);
void GUI_DrawRectangle(POINT X0, POINT Y0, POINT X1, POINT Y1, COLOR C, DRAW_FILL F, DOT_PIXEL Dot);
void GUI_DrawCircle(POINT Xc, POINT Yc, LENGTH R, COLOR C, DRAW_FILL F, DOT_PIXEL Dot);
void GUI_Disbitmap(POINT X, POINT Y, const unsigned char *pBmp, POINT W, POINT H);
void GUI_DisString_EN(POINT X, POINT Y, const char *s, sFONT *Font, COLOR Fondo, COLOR Letra);
void GUI_DisNum(POINT X, POINT Y, int32_t n, sFONT *Font, COLOR Fondo, COLOR Letra);
void GUI_Show(void);  void GUI_INTRO(void);              /* pantallas de bienvenida */
/* Fuentes: Font8, Font12, Font16, Font20, Font24.
   Colores RGB565: WHITE BLACK BLUE RED GREEN CYAN YELLOW MAGENTA GRAY BROWN BRED GRED GBLUE
   Enums: DRAW_FULL/DRAW_EMPTY, DOT_PIXEL_1X1..8X8, DOT_FILL_AROUND, LINE_SOLID/LINE_DOTTED */
extern XGpio gpio0;  extern XSpi SpiInstance;  extern XSpi SpiInstance1;

/* Delay.h */
void delay_ms(unsigned int ms);       /* ademas usleep()/sleep() de "sleep.h" */
```

Uso de la pantalla, igual al `main.c` de la plantilla: para refrescar un número sin
`LCD_Clear`, se reescribe el texto anterior con el color de fondo y luego el nuevo:

```c
GUI_DisString_EN(50, 30, tmp, &Font12, GUI_BACKGROUND, GUI_BACKGROUND); /* borrar */
sprintf(tmp, "%d", read_tmp());
GUI_DisString_EN(50, 30, tmp, &Font12, GUI_BACKGROUND, YELLOW);         /* escribir */
```

Imágenes: `IMG_LCD_Booster.py` (repo PROY02, requiere `numpy` y `matplotlib`) convierte
un `.jpg` en un arreglo de píxeles; se agrega en `LCD_GUI.h` y se dibuja con
`GUI_Disbitmap` (AYUD11). Un sprite de 8×8 a 16×16 cuesta poco; una imagen de 128×128
ocupa 32 KB y tarda en dibujarse.

---


---

## 8. Qué se vio en cada laboratorio y ayudantía (detalle útil)

### LAB03 — IP Core con AXI ([repo](https://github.com/IEE2463-SEP/LAB03-Vivado-IPCore))

*Tools → Create and Package New IP → Create a new AXI4 peripheral*, interfaz S00_AXI
Lite con 4 registros `slv_reg0..3`. Se editan dos archivos: el top `X_v1_0.vhd` (puertos
del usuario) y `X_v1_0_S00_AXI.vhd` (lógica). Después *Re-Package IP* y *Upgrade IP* en el
block design. Archivos: `AXI_LED_Driver_v1_0.vhd`, `AXI_LED_Driver_v1_0_S00_AXI.vhd`,
`LED_Driver.vhd`. Lectura asociada: Zynq y AXI (REF-Lecturas).

### LAB04 — AXI Traffic Generator ([repo](https://github.com/IEE2463-SEP/LAB04-AXI-ATG))

Generar transacciones AXI hacia un IP sin procesador, con archivos `.coe` (direcciones,
datos, control, máscara). Útil como testbench de hardware de un IP.

### LAB05 + AYUD04 — ILA y VIO ([LAB05](https://github.com/IEE2463-SEP/LAB05-Logic-Debug), [AYUD04](https://github.com/IEE2463-SEP/AYUD04-ILA-VIO))

- **ILA** (*Integrated Logic Analyzer*): **observa** señales internas de la FPGA en
  tiempo real y las captura según un *trigger*. No modifica nada.
- **VIO** (*Virtual Input/Output*): **lee y escribe** señales desde el PC (Hardware
  Manager), como switches y LEDs virtuales.
- AYUD04: reemplazar switches/botones por un VIO, ILA sobre los buses de datos y
  direcciones de un mini procesador, y **trigger condicionado** (`finish == 1`, pestaña
  *Probe_Ports*) para capturar solo el ciclo de interés; trigger encadenado opcional.
- Flujo: agregar los IP `ILA`/`VIO` (o *Mark Debug* en nets y *Set Up Debug*), generar
  bitstream (queda un `.ltx` de probes), *Open Hardware Manager → Program Device* con el
  `.ltx`, configurar trigger, *Run Trigger*.
- Para AXI: AYUD05 usa un ILA de tipo **AXI monitor** entre el ATG y el IP.

### LAB06 — MicroBlaze ([repo](https://github.com/IEE2463-SEP/LAB06-Microblaze))

Softcore MicroBlaze con periféricos AXI. Este proyecto no usa MicroBlaze.

### LAB07 + AYUD07 — Interrupciones y AXI Timer ([LAB07](https://github.com/IEE2463-SEP/LAB07-Processor-Interrupts), [AYUD07](https://github.com/IEE2463-SEP/AYUD07-AXI-Timer))

Se vieron con **MicroBlaze + AXI Interrupt Controller (`XIntc`)**. Patrón de AYUD07
(`Timer_Ints.c`):

```c
XTmrCtr_Initialize(TmrCtrInstancePtr, DeviceId);
XIntc_Connect(IntcInstancePtr, IntrId, (XInterruptHandler)XTmrCtr_InterruptHandler,
              (void *)TmrCtrInstancePtr);           /* el driver limpia la interrupcion */
XIntc_Start(IntcInstancePtr, XIN_REAL_MODE);
XIntc_Enable(IntcInstancePtr, IntrId);
Xil_ExceptionInit();
Xil_ExceptionRegisterHandler(XIL_EXCEPTION_ID_INT, (Xil_ExceptionHandler)INTC_HANDLER,
                             IntcInstancePtr);
Xil_ExceptionEnable();
XTmrCtr_SetHandler(TmrCtrInstancePtr, TimerCounterHandler, TmrCtrInstancePtr);
XTmrCtr_SetOptions(TmrCtrInstancePtr, 0, XTC_INT_MODE_OPTION | XTC_AUTO_RELOAD_OPTION);
XTmrCtr_SetResetValue(TmrCtrInstancePtr, 0, RESET_VALUE);
XTmrCtr_Start(TmrCtrInstancePtr, 0);

void TimerCounterHandler(void *CallBackRef, u8 TmrCtrNumber) { /* cada interrupcion */ }
```

En este proyecto el mismo patrón va con `XScuGic` (`XScuGic_LookupConfig`,
`XScuGic_CfgInitialize`, `XScuGic_SetPriorityTriggerType`, `XScuGic_Connect`,
`XScuGic_Enable`, y `XScuGic_InterruptHandler` como handler de excepción), tal como en
el ejemplo Snake.

Sin `XTC_DOWN_COUNT_OPTION` el timer cuenta hacia arriba e interrumpe al desbordar:
período = (2³² − RESET_VALUE) / f_clk. Con cuenta descendente, período = RESET_VALUE /
f_clk (lo que usa `main.c`).

AYUD07 también vio:
- **Los 2 contadores de un mismo AXI Timer** (*Enable Timer 2*), LEDs a 2 Hz y 3 Hz.
  Restricción del ejercicio: las frecuencias debían salir del timer, **no de un contador
  en C**.
- **Modo PWM del AXI Timer** (`test_pwm.c`), que usa los 2 contadores (período y tiempo
  en alto):

```c
XTmrCtr_PwmDisable(TmrCtrInstancePtr);
DutyCycle = XTmrCtr_PwmConfigure(TmrCtrInstancePtr, Period, HighTime); /* en ns */
XTmrCtr_PwmEnable(TmrCtrInstancePtr);
```

### LAB08 + AYUD08 — Debug y Boot ([LAB08](https://github.com/IEE2463-SEP/LAB08-Microblaze-Debug), [AYUD08](https://github.com/IEE2463-SEP/AYUD08-Boot))

- **Debug en Vitis:** *Debug As → Launch Hardware*, breakpoints, *Step Over* (F6),
  ventana *Expressions* para ver variables. Sirve para el punto del informe "validar el C
  con debug, capturando una interrupción" (breakpoint dentro de `handler_luz` o
  `handler_timers`).
- **Boot desde QSPI (AC4):** *Create Boot Image* con **FSBL + bitstream + ELF** (en ese
  orden; el FSBL va primero porque configura el PS, carga el bitstream y luego salta a la
  aplicación); *Xilinx → Program Flash*, *Flash Type* `qspi-x4-single`; **JP5 en QSPI**;
  probar sin PC. La plataforma `P2_plat` ya genera el FSBL (`zynq_fsbl`).
- AYUD08 exigió explícitamente macros, arreglos y funciones con firma dada
  (`int LeerIntento(int anterior); void Parpadear(int patron, int veces, int semiperiodo_ms);`).
  Ese es el estilo que se espera para AC2.

### LAB09 + AYUD09 — UART ([LAB09](https://github.com/IEE2463-SEP/LAB09-UART-Multiprocesador), [AYUD09](https://github.com/IEE2463-SEP/AYUD09-UART))

- UART1 del PS a 115200 8N1; terminal de Vitis o CoolTerm. App creada desde **Hello
  World** (deja la UART como stdin/stdout).
- LAB09: driver `XUartPs` (ejemplo polled de Xilinx, `LAB09_UART.c`) y debug de
  MicroBlaze + PS a la vez.
- AYUD09: "máquina expendedora" por consola con `struct Producto`, búsqueda por código,
  menú con `inbyte()` (sin Enter), `scanf` de dos valores en una línea, `outbyte` para
  imprimir puntos. Detalles que se enseñaron:

```c
char opcion = inbyte();              /* una tecla, sin Enter; ignorar '\r' y '\n' */
scanf(" %3s", codigo);               /* string: sin & y con espacio inicial */
scanf(" %3s %d", codigo, &cantidad); /* dos valores en una linea: "B2 5" */
xil_printf("Texto\r\n");             /* sin %f */
```

### LAB10 + AYUD11 — Booster, SPI, pantalla y ADC ([LAB10](https://github.com/IEE2463-SEP/LAB10-Peripherals-Zybo-Booster), [AYUD11](https://github.com/IEE2463-SEP/AYUD11-SPI))

- 2 AXI Quad SPI (pantalla con MOSI/SCLK/CS; ADC), AXI GPIO de 2 canales para RS/RST.
  Configurar los bloques igual que el video para que los drivers funcionen sin cambios.
- Drivers `LCD_SPI`, `LCD_Driver`, `LCD_GUI`, `ADC`; `main.c` que muestra joystick,
  acelerómetro, potenciómetros, micrófono, temperatura y luz en el LCD.
- Ejercicio AYUD11: **foto propia en el LCD** con `IMG_LCD_Booster.py`.
- LAB10 cubrió también el hardware de la tarjeta adaptadora y el funcionamiento de un ADC
  (lectura 10), y la lectura de CAN (lectura 9).

### AYUD10 — I2C y buzzer ([repo](https://github.com/IEE2463-SEP/AYUD10-I2C-Buzzer))

- AXI IIC con SCL a **100 kHz**; `read_tmp()` y `read_opt()`; datasheets TMP006 y
  OPT3001 en el repo.
- IP/módulo `BUZZER` (4 tonos con BTN1, 4 amplitudes con BTN0, silencio con BTN_JY).
  Código de la plantilla (reutilizable como núcleo del IP de música):

```vhdl
-- BUZZER.vhd (plantilla del curso): PWM cuyo periodo es FRECUENCIA ciclos de reloj
process (clk) begin
  if rising_edge(clk) then
    if (BTN_JY = '1') then counter_PWM <= (others => '0');       -- silencio
    elsif (counter_PWM <= FRECUENCIA) then counter_PWM <= counter_PWM + 1;
    else counter_PWM <= (others => '0');
    end if;
  end if;
end process;
FRECUENCIA <= X"98968" when (counter_BTN1 = b"11") else X"2625A" when (counter_BTN1 = b"10") else
              X"12DDC" when (counter_BTN1 = b"01") else X"0F424";
AMPLITUD   <= shift_right(FRECUENCIA,1) when (counter_BTN0 = b"11") else  -- 50 %
              shift_right(FRECUENCIA,2) when (counter_BTN0 = b"10") else  -- 25 %
              shift_right(FRECUENCIA,3) when (counter_BTN0 = b"01") else  -- 12,5 %
              shift_right(FRECUENCIA,4);                                  -- 6,25 %
BUZZER_PWM <= '1' when (AMPLITUD >= counter_PWM) else '0';
```

- **Actividad de la ayudantía:** alarma de temperatura, **agregando un puerto AXI al
  `BUZZER`** para que la frecuencia la fije el PS (`Alertar()`; ej. 18–26 °C → 200–4000 Hz
  lineal, duty 50 %).
- **Problema propuesto:** theremin con el OPT3001: `read_opt()` en lux con
  `lux = 0,01 · 2^E · R`; reemplazar `sleep(1)` por un retardo coherente con el tiempo de
  conversión de la config `0xC410`; función `Theremin()` (5–300 lux → 2000–200 Hz inverso).
- Conclusión importante: **"IP de buzzer con AXI configurado desde el PS" ya se vio en
  AYUD10**, así que AO3 no da originalidad por sí solo; el aporte está en la secuencia
  musical, la configuración por UART y su integración con el juego.

### AYUD05 — IP AXI con PWM ([repo](https://github.com/IEE2463-SEP/AYUD05-AXI-RGB))

`RGB_driver`: IP AXI que compara registros contra un contador diente de sierra para
generar PWM en el LED RGB; ATG con `.coe`; ILA tipo AXI monitor. Lógica de usuario:

```vhdl
process(clk) begin
  if rising_edge(clk) then
    if (counter_PWM < PWM_COUNTER_MAX) then counter_PWM <= counter_PWM + 1;
    else counter_PWM <= (others => '0'); end if;
  end if;
end process;
Buff <= unsigned(slv_reg0) when (sw = b"00") else unsigned(slv_reg1) when (sw = b"01") else
        unsigned(slv_reg2) when (sw = b"10") else unsigned(slv_reg3);
```

Ejercicio: 16 colores de una tabla con LUT por switches y parpadeo; reloj de 125 MHz en
ese diseño (en este proyecto el reloj AXI es 100 MHz).

### AYUD06 — `Xil_In32` / `Xil_Out32` ([repo](https://github.com/IEE2463-SEP/AYUD06-XilIn-XilOut))

Acceso directo a registros, sin drivers:

```c
#include "xil_io.h"
Xil_Out32(XPAR_LED_DRIVER_0_S00_AXI_BASEADDR + 0,  valor0);   /* slv_reg0 */
Xil_Out32(XPAR_LED_DRIVER_0_S00_AXI_BASEADDR + 4,  valor1);   /* slv_reg1 */
u32 sw = Xil_In32(XPAR_AXI_GPIO_0_BASEADDR);                  /* GPIO canal 1, dato */
Xil_Out32(XPAR_AXI_GPIO_0_BASEADDR + 8, sw);                  /* GPIO canal 2, dato */
```

Ejercicio: IP propio con mapa `CTRL 0x00` (EN), `DUTY 0x04` (R/G/B en 8 bits c/u), `SW
0x08` (solo lectura), `ID 0x0C` = `0x24632026` (solo lectura). Se enseñó a **modificar la
lógica de lectura generada por Vivado para que un registro sea de solo lectura** y a
verificar la dirección base leyendo `ID` al arrancar. Buen patrón para el IP de música.

### Ejemplo Snake — PROY02-Ejemplo ([repo](https://github.com/IEE2463-SEP/PROY02-Ejemplo))

El ejemplo más cercano: Zynq PS + `XScuGic`, **2 AXI Timer + `axi_gpio_luz`** (mismos
nombres que este proyecto), música con IP `axi_musica` + `Cancion.vhd`, nivel de
dificultad pedido por `scanf`, umbrales del OPT3001:

```c
u8 config3[3] = {0x01, 0xC4, 0x18};  /* config (la plantilla usa 0xC410) */
u8 config[3]  = {0x03, 0x48, 0x9A};  /* limite alto: E=4, R=0x89A -> 352,32 lux */
u8 config1[3] = {0x02, 0x1A, 0x9A};  /* limite bajo: E=1, R=0xA9A -> 54,28 lux */
XIic_Send(iic.BaseAddress, OPT_ADDR, config3, 3, XIIC_STOP);
```

(Los comentarios originales del ejemplo dicen otros valores en lux; los de arriba son el
cálculo con `lux = 0,01·2^E·R`.)

`Cancion.vhd` del Snake: ROM de 16 notas (período en ciclos de un reloj de 125 MHz, p.
ej. `x"4DD9E"` = 318 878 ciclos ≈ 392 Hz = G4) que avanza cada 0,3 s; `axi_musica` toma
esa frecuencia, usa `slv_reg0` como pausa y genera el PWM con duty 50 %. Si se reutiliza,
**citarlo** y recalcular los períodos para **100 MHz**.

Otros proyectos de semestres anteriores (1S24, 2S24, 2S25; entre ellos un Duck Hunt de
1S24) están en una carpeta local del grupo, fuera de este repo.

---


---

## 9. Otros proyectos de referencia

- **Ejemplo Snake (PROY02-Ejemplo)**: el más parecido (ver detalle en la sección de
  labs). De ahí sale la idea de 2 AXI Timer + `axi_gpio_luz` + Concat y la de un IP
  `axi_musica`. Citarlo.
- **Proyecto 1 del grupo (Batalla Naval, VHDL puro con ATG, SmartConnect, VIO e ILA)**: su
  informe es el modelo de estilo del informe actual. El profesor lo corrigió así:
  Arquitectura 0,7/1 (diagrama sin los datos que viajan y sin todos los bloques:
  debounce, divisor de reloj, SmartConnect); Actividades 1,125/1,5 (no listaron AC7, que
  debía aparecer con 0 %); Resultados 3/3 (le gustaron las mediciones con figuras
  numeradas, ciclos y valores marcados); Implementación 0,75 (faltó decir qué NO se
  resolvió y un párrafo quedó inconcluso); Conclusiones 0,15/0,2 (tenían datos pero no
  hablaban del juego: desempeño, recursos); Trabajos futuros 0,2/0,2. También: resumen
  de más de 250 palabras e instrucciones de la plantilla sin borrar. **Usar esto como
  checklist.**
- Proyectos de semestres anteriores (1S24, 2S24, 2S25; entre ellos un Duck Hunt) están en
  una carpeta local del grupo, fuera del repo; no se han revisado para este proyecto.

---


## 10. Qué NO se vio en el curso (originalidad y citas obligatorias)

Revisión de los repositorios de labs y ayudantías de 2026-2. Lo que aparece aquí **no se
enseñó** (o solo aparece en un ejemplo de proyecto, no en clases), así que **si se usa,
se cita la fuente** de donde se aprendió; además puede valer el punto de originalidad.

| Funcionalidad | Situación | Fuente a citar si se usa |
| :--- | :--- | :--- |
| Tarjeta SD con `xilffs` (FatFs) | No vista; es el AC7 "desafío" | Xilinx `xilffs` (UG/ejemplo `xilffs_polled_example.c`), FatFs (ChaN) |
| Interrupciones del PS con `XScuGic` | No hubo lab (se vio con `XIntc`); aparece en el ejemplo Snake | Xilinx `xscugic` examples, Zynq TRM (UG585) cap. GIC; ejemplo Snake |
| Timer privado del Cortex-A9 (`XScuTimer`), watchdog (`XScuWdt`) | No visto | Xilinx `xscutimer_intr_example.c`, UG585 |
| XADC interno (temperatura del chip, voltajes) | No visto | Xilinx `xadcps` examples, UG480 |
| DMA (AXI DMA o DMA del PS) | No visto | PG021 (AXI DMA), UG585 |
| Segundo núcleo ARM (AMP) | No visto (LAB09 fue MicroBlaze + PS) | Xilinx XAPP1079 |
| PS GPIO por MIO/EMIO (botones de la Zybo) | No visto | Xilinx `xgpiops` examples, manual Zybo Z7 |
| Interrupción GPIO por cualquier flanco en AXI GPIO | Visto parcialmente (LAB07 con XIntc) | PG144 (AXI GPIO) |
| LFSR / números aleatorios en hardware | No visto | Cualquier referencia de LFSR (p. ej. XAPP052) |
| Procesamiento del micrófono en VHDL (envolvente, detector de aplauso) | No visto | Referencia del método usado |
| HLS (Vitis HLS) | No visto | UG902/UG1399 |
| Doble buffer / framebuffer en BRAM para la pantalla | No visto | Referencia del método |
| `XTC_DOWN_COUNT_OPTION` del AXI Timer | No visto explícitamente (AYUD07 usó cuenta ascendente) | PG079 (AXI Timer), driver `xtmrctr` |

Lo que **sí se vio** (no da originalidad): VHDL, testbench, IP AXI propio, ATG, ILA/VIO,
MicroBlaze, `XIntc`, AXI Timer (interrupciones, 2 contadores, PWM), debug en Vitis, boot
QSPI, `Xil_In32/Out32`, UART por consola, I2C con TMP006/OPT3001, buzzer con puerto AXI,
SPI con LCD y ADC, imágenes en el LCD.

Candidatos razonables de originalidad para este proyecto, en orden de costo: **SD con
`xilffs`** (cubre AC7 a la vez), interrupciones del OPT3001 configuradas por registros con
`XScuGic` (discutible, está en el ejemplo Snake), detector de aplauso en VHDL, `XScuTimer`.

---


---

## 12. Trampas conocidas (ya resueltas, no repetirlas)

- **Plantilla de Vitis rota en 2020.1** (corregido, se declara como modificación propia):
  `LCD_GUI.h` declaraba dos veces el arreglo `intro`; `Delay.c` incluía `<unistd.h>`, que
  choca con `sleep.h`.
- **Makefile del driver de un IP propio** (Vivado 2020.1) no compila en Windows: usar
  `$(wildcard *.c)` etc. Ya corregido en `ip_repo/axi_musica_1.0/drivers/.../Makefile`.
- **Archivo `.c` nuevo en la app**: el `makefile` de `vitis/P2_app/Debug` lo genera Vitis;
  si se agrega un archivo y se compila con `make` a mano da "undefined reference". Compilar
  desde Vitis o con `xsct` (`app build -name P2_app`), que regenera el makefile.
- **I2C pegado después de reprogramar**: si la placa se reprograma por JTAG a mitad de una
  transacción I2C, el OPT3001 no responde unos segundos ("OPT3001: fallo la
  configuracion", luz 0, temperatura -1). Arreglo en `main.c`: antes de configurar, una
  lectura a cada dirección 0x08–0x77 y hasta 3 intentos. No sacarlo.
- **El buzzer hace saltar el micrófono** (están en la misma placa): por eso el micrófono
  se ignora mientras suena (`musica_ocupada`) y la partida no tiene melodía, solo bips.
- **Medir int/s contando ticks es engañoso**: si el ciclo principal tarda más de 33 ms
  se pierden ticks. Se mide cerrando el segundo dentro de la interrupción del Timer 1.
- **`read_opt()` de la plantilla reescribe la config** del OPT3001 en cada lectura; no se
  usa, se lee con `opt3001_leer_reg`.
- `scanf` bloquea: la configuración por UART usa `XUartPs_IsReceiveData` con tiempo límite.
- Desde `xsct`, escribir en direcciones de la PL (ej. `mwr 0x43C00000 0`) exige
  `configparams force-mem-access 1`; si no, "Blocked address".
- OneDrive y rutas largas rompen la compilación: el proyecto vive en `C:\SEP\proyecto2`.
- Advertencias críticas esperables de la plantilla: `PCW_UIPARAM_DDR_DQS_TO_CLK_DELAY_*`
  negativos. No son errores.
- `regenerar_vivado.bat` recrea todo con los scripts 01 → 05 → 03. Si se cambia el block
  design por GUI, copiar el cambio también a `scripts/05_hw_final.tcl`.

---

## 13. Repo y flujo de trabajo

```
SEP-Proyecto2/
├─ README.md                  explicación para los integrantes (qué, cómo, datos)
├─ CONTEXT.md                 este archivo
├─ vivado/P2_SEP.xpr          proyecto de Vivado (fuentes versionadas)
├─ hw/P2_SEP.xsa              hardware exportado con bitstream (lo usa Vitis)
├─ ip_repo/axi_musica_1.0/    IP propio
├─ sim/tb_axi_musica.vhd      testbench del IP
├─ constraints/               .xdc
├─ vitis_src/                 C (main.c, musica.c/.h, record_sd.c/.h + drivers plantilla)
├─ scripts/                   01-02 avance, 05 hardware final, 03 compilar, 04 Vitis,
│                             sim_axi_musica.bat
├─ docs/diagrama_final.*      diagrama de bloques
├─ docs/informe/              informe LaTeX (informe.tex, figuras/, clases de IEEE Access)
├─ abrir_vivado.bat, crear_vitis.bat, regenerar_vivado.bat
└─ plantilla/                 Proyecto_Base_Booster_2025 oficial (no se edita)
```

- Hardware: `abrir_vivado.bat` → editar → *Generate Bitstream* → *Export Hardware*
  (con bitstream) a `hw/P2_SEP.xsa`. Después en Vitis *Update Hardware Specification* o
  borrar `vitis/` y correr `crear_vitis.bat` (crea la plataforma con `xilffs`).
- Software: editar en `vitis_src/`, copiar a `vitis/P2_app/src/`, compilar y *Run As →
  Launch Hardware*. Consola en el COM de la Zybo a 115200 8N1.

### 13.1 Correr y probar sin abrir las GUI (lo que usa la IA en el PC de Lucas)

- Programar y correr: `xsct` con `connect`, `targets -set -filter {name =~ "APU*"}`,
  `rst -system`, `fpga -file <bit>`, `loadhw -hw <xsa>`, `source ps7_init.tcl`,
  `ps7_init`, `ps7_post_config`, `targets -set -filter {name =~ "*A9*#0"}`, `dow <elf>`,
  `con` (los archivos están en `vitis/P2_plat/export/P2_plat/hw/` y
  `vitis/P2_app/Debug/P2_app.elf`).
- Consola: leer el puerto COM (115200 8N1) y responder las preguntas de la música.
- Breakpoint: `memmap -file <elf>`, `bpadd -addr &handler_luz`, `con`, luego `bt` y
  `print <variable>`.
- ILA sin reprogramar: Vivado en modo batch, `open_hw_manager`, `connect_hw_server`,
  `open_hw_target`, `PROBES.FILE` = `vivado/P2_SEP.runs/impl_1/DEMO_wrapper.ltx`,
  `refresh_hw_device`, trigger `net_slot_0_axi_awaddr == 4` y `awvalid == 1`,
  `run_hw_ila`, `upload_hw_ila_data`, `write_hw_ila_data -csv_file`.
- **Antes de cualquier prueba sin supervisión: versión muda** (en la copia de compilación,
  `Xil_Out32(m->base + MUS_CTRL, 0)`), para que el buzzer no suene.

### 13.2 Entrega final (formato del enunciado)

- PDF en Canvas llamado `9.pdf` con solo: número de grupo, link de OneDrive y link de
  YouTube.
- En OneDrive, máximo 3 archivos: informe PDF con el nombre del proyecto, video
  (opcional si está en YouTube) y un `.zip` con los proyectos de Vivado (*File → Project →
  Archive*) y Vitis exportados, con `ip_repo/` incluido. El compañero debe probar que el
  `.zip` abre en su PC. Más de 3 archivos o nombres incorrectos: −1 punto.
- Fecha: 23:59 del día de la programación semestral (revisar en Canvas).

---

## 14. Ejemplos de pedidos

- "Con estos valores medidos (silencio 512, aplausos 750–900), ajusta `MIC_UMBRAL` en
  `main.c` sin cambiar nada más."
- "Revisa `main.c` contra la rúbrica de código (punteros, structs, comentarios) y lista lo
  que restaría puntos. No agregues funcionalidades."
- "Completa los `\pend` de la sección Resultados del informe con estas capturas: ...
  imitando el estilo del informe de Batalla Naval."
- "Arma el guion del video (5–15 min) con las 4 partes del enunciado y las 7
  actividades."
