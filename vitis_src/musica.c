/* musica.c - manejo del IP axi_musica (AO3, AC6)
 * registros con Xil_Out32/Xil_In32 como en AYUD06, consola como en AYUD09 */
#include "xil_io.h"
#include "xil_printf.h"
#include "xstatus.h"
#include "xuartps_hw.h"
#include "xparameters.h"
#include "sleep.h"
#include "musica.h"

/* periodo = 100 MHz / f */
#define DO4  382219
#define RE4  340530
#define MI4  303370
#define FA4  286344
#define SOL4 255102
#define LA4  227273
#define SI4  202478
#define DO5  191113
#define RE5  170262
#define MI5  151688
#define SOL5 127553
#define SIL  0          /* silencio */

#define LARGO 16

/* melodias del grupo, 16 notas cada una */
static const u32 canciones[4][LARGO] = {
    /* menu */  {DO4, MI4, SOL4, MI4, DO4, MI4, SOL4, DO5, SOL4, MI4, RE4, MI4, DO4, SIL, SIL, SIL},
    /* juego */ {SOL4, SOL4, LA4, SOL4, DO5, SI4, SIL, SOL4, SOL4, LA4, SOL4, RE5, DO5, SIL, SIL, SIL},
    /* noche */ {LA4, SIL, MI4, SIL, LA4, SIL, DO5, SI4, LA4, SIL, MI4, SIL, FA4, MI4, RE4, SIL},
    /* fin */   {DO5, SOL4, MI4, DO4, SIL, SIL, SIL, SIL, SIL, SIL, SIL, SIL, SIL, SIL, SIL, SIL},
};

/* espera una tecla hasta ms milisegundos. 0 si no llego nada */
static char esperar_tecla(int ms)
{
    while (ms > 0) {
        if (XUartPs_IsReceiveData(STDIN_BASEADDRESS))
            return inbyte();
        usleep(1000);
        ms--;
    }
    return 0;
}

/* lee un numero de una cifra entre min y max. Si no llega o no sirve, usa def */
static u8 leer_numero(const char *pregunta, u8 min, u8 max, u8 def)
{
    char c;
    xil_printf("%s (%d-%d, def %d): ", pregunta, min, max, def);
    c = esperar_tecla(5000);
    if (c >= '0' + min && c <= '0' + max) {
        xil_printf("%c\r\n", c);
        return (u8)(c - '0');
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
    if (Xil_In32(m->base + MUS_ID) != MUS_ID_OK) {
        xil_printf("musica: ID malo, revisar direccion\r\n");
        return XST_FAILURE;
    }
    Xil_Out32(m->base + MUS_VOLUMEN, m->volumen);
    Xil_Out32(m->base + MUS_CTRL, 1);
    return XST_SUCCESS;
}

/* AO3: config del IP desde la consola. Sin PC (boot QSPI) usa los def */
void musica_pedir_config_uart(Musica *m)
{
    xil_printf("Configurar musica? apretar una tecla (5 s)\r\n");
    if (!esperar_tecla(5000)) {
        xil_printf("sin consola, valores por defecto\r\n");
    } else {
        m->volumen = leer_numero("Volumen 0 fuerte 3 suave", 0, 3, m->volumen);
        m->tempo   = leer_numero("Tempo (ticks por nota)", 2, 9, m->tempo);
        m->cancion = leer_numero("Cancion del menu", 0, 3, m->cancion);
    }
    Xil_Out32(m->base + MUS_VOLUMEN, m->volumen);
    xil_printf("musica: vol=%d tempo=%d cancion=%d\r\n", m->volumen, m->tempo, m->cancion);
}

void musica_poner(Musica *m, u8 cancion)
{
    if (cancion == m->cancion) return;
    m->cancion = cancion;
    m->nota = 0;
    m->cuenta = 0;
}

/* llamar en cada tick del juego (30 Hz) */
void musica_tick(Musica *m)
{
    if (m->bip > 0) {          /* el bip tapa la melodia */
        m->bip--;
        Xil_Out32(m->base + MUS_PERIODO, SOL5);
        return;
    }
    Xil_Out32(m->base + MUS_PERIODO, canciones[m->cancion][m->nota]);
    m->cuenta++;
    if (m->cuenta >= m->tempo) {
        m->cuenta = 0;
        m->nota = (m->nota + 1) % LARGO;
    }
}

void musica_bip(Musica *m)
{
    m->bip = 3;    /* 3 ticks = 100 ms */
}
