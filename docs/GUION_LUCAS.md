# Parte de Lucas · texto para leer

Slides 1–8 (~4 min) y la demo (~2 min). Es el mismo contenido de `GUION_VIDEO.md`, pero
escrito para decirlo en voz alta. No hay que leerlo palabra por palabra: sirve de apoyo.

## Antes de grabar

- **OBS:** una escena con la pantalla completa (slides y Vivado) y otra con la cámara a la
  Zybo y la consola en un costado. Probar que el micrófono del PC se escuche.
- **Slides:** abrir el link y ponerlas en pantalla completa con *Presentar*.
- **Vivado:** abrir `vivado/P2_SEP.xpr` → *Open Block Design* (DEMO), para mostrarlo en la slide 8.
- **Placa:** la Zybo conectada por USB, la BoosterPack puesta y la microSD adentro.
- **Consola:** en Vitis, la pestaña *Vitis Serial Terminal* conectada a COM3 a 115200.
- **Manos:** el video no debe mostrar personas; aplaudir fuera del cuadro de la cámara.

---

## Slides 1–8

**1 · Portada (10 s)**
> Hola, somos el grupo 9, Lucas Martin y Daniel Haddad. Nuestro proyecto se llama Flappy por
> voz. Yo voy a mostrar la idea y los diagramas, Daniel explica cada actividad con su código,
> y al final muestro la demo en la placa.

**2 · El juego (40 s)**
> Es un Flappy Bird que no se juega con botones, sino con el cuerpo y el ambiente. El pájaro
> cae solo, y cuando uno aplaude, sube: eso lo capta el micrófono de la BoosterPack. Hay que
> pasar por el hueco de los tubos, y cada tubo suma un punto. Si uno inclina la placa, los
> tubos van más rápido o más lento, con el acelerómetro. Y si se apaga la luz de la pieza,
> el juego pasa a modo noche, que es más difícil, con el sensor de luz OPT3001.
> Además, la música la genera un IP Core que hicimos nosotros, y el récord queda guardado en
> la microSD, así que no se pierde al apagar. La idea se basa en Flappy Bird; lo nuestro es
> el control por sensores, la música y el récord.

**3 · Diagrama del sistema (60 s)**
> Este es el diagrama de bloques. A la izquierda, la BoosterPack: a la pantalla mandamos la
> imagen en RGB565, 16 bits por píxel, por SPI. El ADC nos entrega muestras de 10 bits del
> micrófono y del acelerómetro. Los sensores de luz y temperatura se leen por I2C, en
> registros de 16 bits, y el sensor de luz además tiene un pin de aviso de 1 bit.
> Al centro, la parte de Vivado: cada periférico tiene su bloque AXI, y todos llegan al
> procesador por el AXI Interconnect, con AXI4-Lite de 32 bits. Hay dos timers, y el Concat
> junta sus interrupciones con la del sensor de luz y las entrega al procesador como IRQ 61,
> 62 y 63. Nuestro IP, axi_musica, saca una señal PWM de 1 bit al buzzer, por el pin T14, y
> el System ILA mira su bus.
> A la derecha, el programa en C. Abajo, el PC: por la consola UART se configura el volumen
> y el tempo de la música, y por JTAG vemos el ILA. Y la microSD guarda el archivo
> record.txt. Los colores indican a qué actividad pertenece cada bloque, y en cursiva dice
> de dónde sale.

**4 · Bloques propios (30 s)**
> Lo que hicimos nosotros. En hardware, el IP axi_musica: un periférico AXI4-Lite con
> cuatro registros, encendido, período de la nota, volumen y un ID de solo lectura, y que
> genera la onda del buzzer. Partimos de la plantilla AXI que genera Vivado, como en el
> Lab 3; el PWM se basa en el BUZZER.vhd de la ayudantía 10, y el registro de ID en la
> ayudantía 6. En software, el main.c con el juego, musica.c y record_sd.c, más el
> testbench que valida el IP. De la plantilla solo cambiamos Delay.c y LCD_GUI.h, un
> cambio mínimo en cada uno para que compilara.

**5 · Bloques externos (30 s)**
> Lo que no hicimos: los IP de Xilinx, que configuramos y conectamos nosotros, y la
> plantilla del proyecto, con los drivers de la pantalla, el ADC y el I2C. La conexión de
> los dos timers con la interrupción de luz y el Concat la armamos siguiendo el Lab 7 y el
> proyecto Snake de ejemplo. Y la librería xilffs, para leer y escribir la microSD, no se vio
> en el curso: es nuestro punto de originalidad, y Daniel la explica más adelante.

**6 · Diagrama de flujo (40 s)**
> Así funciona el programa. Al encender, se inician los periféricos, se escriben los
> registros del sensor de luz y se mide la luz de la pieza. Después se mide el micrófono en
> silencio, se lee el récord de la SD y se pregunta el volumen y el tempo por la consola.
> Al final parten los timers.
> Las interrupciones son cortas: solo levantan banderas. El ciclo principal revisa esas
> banderas: si hubo un evento de luz, cambia entre día y noche, y cada 33 milisegundos avanza
> la música y ejecuta el estado actual.
> La máquina de estados tiene tres estados: del menú se pasa a jugar con un aplauso, al
> chocar se pasa al fin, y con otro aplauso se vuelve al menú. Un detalle: mientras suena el
> buzzer el micrófono se ignora, porque si no el juego escucha su propia música como si
> fueran aplausos.

**7 · Checklist (20 s)**
> En resumen, logramos las tres actividades obligatorias y cuatro complementarias: la AC1,
> AC2, AC6 y AC7. No hicimos la AC3, AC4 ni AC5.

**8 · Block design en Vivado (30 s)** → cambiar a Vivado y hacer zoom.
> Estos son los mismos bloques del diagrama, ahora en Vivado. A la izquierda, el ZYNQ y el
> AXI Interconnect, que lleva el bus a cada periférico; abajo, el Concat con las tres
> interrupciones. Ahora Daniel muestra dónde está cada actividad en Vivado y Vitis.

---

## Slide 20 · Demo (~2 min)

Escena de la cámara. **Silencio al cargar el programa**, porque se mide el micrófono en reposo.

| Paso | Qué hacer | Qué decir |
| :---: | :--- | :--- |
| 1 | Cargar desde Vitis (*Run As → Launch on Hardware*) con la consola abierta | "Cargamos el programa. En la consola se ven los registros del sensor de luz, la luz medida, que la SD está bien y el récord guardado." |
| 2 | Cuando salga "Configurar musica?", apretar una tecla antes de 5 s; luego elegir volumen (0–3) y tempo (2–9) | "Por la UART configuramos el volumen y el tempo del IP de música." |
| 3 | Zoom a la pantalla en el menú | "En el menú suena la melodía. Abajo se ven las interrupciones por segundo, 30 y 200, y los tres registros del sensor de luz." |
| 4 | Inclinar la placa | "Si inclino la placa, cambia la velocidad de los tubos." |
| 5 | Tapar el sensor de luz; después destaparlo | "Si tapo el sensor, la interrupción de luz pasa el juego a modo noche: cambia el modo y sube el contador de interrupciones de luz." |
| 6 | Esperar que termine la melodía, aplaudir y jugar | "Aplaudo y parte el juego. Cada aplauso hace subir al pájaro, y cada punto suena un bip." |
| 7 | Chocar | "Al chocar sale el fin, con su melodía. Si se batió el récord, se guarda en la SD." |
| 8 | Apagar la placa, prenderla y volver a cargar | "Apagamos la placa, la volvemos a cargar y el récord sigue ahí, porque quedó en la tarjeta." |

Cerrar con: "Eso es Flappy por voz. Gracias."
