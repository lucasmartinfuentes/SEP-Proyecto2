/* musica.c - IP axi_musica (AO3, AC6)
 * Registros con Xil_Out32/Xil_In32
 */

#include "xil_io.h"
#include "xil_printf.h"
#include "xstatus.h"
#include "xuartps_hw.h"
#include "xparameters.h"
#include "sleep.h"
#include "musica.h"

/* Frecuencias: periodo = 100 MHz / frecuencia */

/* Octava 4 */
#define DO4 382219
#define RE4 340530
#define MI4 303370
#define FA4 286344
#define SOL4 255102
#define LA4 227273
#define SI4 202478

/* Octava 5 */
#define DO5 191113
#define RE5 170262
#define MI5 151685
#define FA5 143172
#define SOL5 127553
#define LA5 113636
#define SI5 101239

/* Silencio */
#define SIL 0

/* 20 casillas: las que no se escriben quedan en 0 = SIL, asi cada
 * cancion termina en silencio y el mic vuelve a escuchar */
#define LARGO 20

/* Melodias del grupo.
 * Se reproducen una vez y luego se detienen.
 */

u32 canciones[2][LARGO] = {

    /* MENU - estilo The Amazing Digital Circus */
    {
        DO5, SOL4, MI4, SOL4,
        DO5, MI5, SOL5, MI5,
        RE5, SI4, SOL4, SI4,
        RE5, DO5, SOL4, MI4
    },

    /* FIN - cierre de la melodia */
    {
        DO5, MI5, SOL5, DO5,
        SI4, SOL4, MI4, SOL4,
        DO5, SIL, SIL, SIL,
        DO4, SIL, SIL, SIL
    }

};

/* espera una tecla hasta ms milisegundos. 0 si no llego nada.
 * ignora los Enter (\r \n), como en AYUD09 */
char esperar_tecla(int ms)
{
    char c;
    while (ms > 0) {
        if (XUartPs_IsReceiveData(STDIN_BASEADDRESS)) {
            c = inbyte();
            if (c != '\r' && c != '\n') return c;
        }
        usleep(1000);
        ms--;
    }
    return 0;
}

/* lee una cifra entre min y max. Si no sirve, deja def */
u8 leer_numero(char *pregunta, u8 min, u8 max, u8 def)
{
    char c;
    xil_printf("%s (%d-%d): ", pregunta, min, max);
    c = esperar_tecla(5000);
    if (c >= '0' + min && c <= '0' + max) {
        xil_printf("%c\r\n", c);
        return c - '0';
    }
    xil_printf("-> %d\r\n", def);
    return def;
}

int musica_init(Musica *m, u32 base)
{
    m->base = base;
    m->volumen = 3;
    m->tempo = 6;
    m->cancion = CANCION_MENU;
    m->nota = 0;
    m->cuenta = 0;
    m->bip = 0;
    m->silencio = 0;
    if (Xil_In32(m->base + MUS_ID) != MUS_ID_OK) {   /* el IP esta donde creemos? */
        xil_printf("musica: ID malo\r\n");
        return XST_FAILURE;
    }
    Xil_Out32(m->base + MUS_VOLUMEN, m->volumen);
    Xil_Out32(m->base + MUS_CTRL, 1);
    return XST_SUCCESS;
}

/* AO3: volumen y tempo desde la consola. Sin PC sigue con los de init */
void musica_pedir_config_uart(Musica *m)
{
    xil_printf("Configurar musica? apretar una tecla (5 s)\r\n");
    if (esperar_tecla(5000)) {
        m->volumen = leer_numero("Volumen 0 fuerte 3 suave", 0, 3, m->volumen);
        m->tempo   = leer_numero("Tempo (ticks por nota)", 2, 9, m->tempo);
    }
    Xil_Out32(m->base + MUS_VOLUMEN, m->volumen);
    xil_printf("musica: vol=%d tempo=%d\r\n", m->volumen, m->tempo);
}

/* cambia de cancion y parte desde la primera nota */
void musica_poner(Musica *m, u8 cancion)
{
    if (cancion == m->cancion) return;
    m->cancion = cancion;
    m->nota = 0;
    m->cuenta = 0;
}

/* cada tick (30 Hz): escribe en el IP la nota que toca */
void musica_tick(Musica *m)
{
    u32 periodo;

    if (m->bip > 0) {          /* el bip tapa la melodia */
        m->bip--;
        periodo = SOL5;
    } else {
        periodo = canciones[m->cancion][m->nota];
        m->cuenta++;
        if (m->cuenta >= m->tempo) {
            m->cuenta = 0;
            if (m->nota < LARGO - 1) m->nota++;    /* al final se queda en SIL */
        }
    }
    Xil_Out32(m->base + MUS_PERIODO, periodo);

    if (periodo != SIL) m->silencio = 0;
    else if (m->silencio < 255) m->silencio++;
}

/* 1 si el buzzer suena o paro hace poco: ahi el mic no sirve */
int musica_ocupada(Musica *m)
{
    return m->silencio < 3;
}

void musica_bip(Musica *m)
{
    m->bip = 2;    /* 2 ticks = 67 ms */
}
