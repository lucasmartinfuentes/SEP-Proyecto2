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
/* suenan una vez y se callan (el mic escucha al buzzer) */
static const u32 canciones[5][LARGO] = {
    /* menu */  {DO4, MI4, SOL4, MI4, DO4, MI4, SOL4, DO5, SOL4, MI4, RE4, MI4, DO4, SIL, SIL, SIL},
    /* menu2 */ {SOL4, SOL4, LA4, SOL4, DO5, SI4, SIL, SOL4, SOL4, LA4, SOL4, RE5, DO5, SIL, SIL, SIL},
    /* noche */ {LA4, SIL, MI4, SIL, LA4, SIL, DO5, SI4, LA4, SIL, MI4, SIL, FA4, MI4, RE4, SIL},
    /* fin */   {DO5, SOL4, MI4, DO4, SIL, SIL, SIL, SIL, SIL, SIL, SIL, SIL, SIL, SIL, SIL, SIL},
    /* nada */  {SIL},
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
    m->silencio = 0;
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
        m->cancion = leer_numero("Cancion del menu", 0, 1, m->cancion);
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
int musica_ocupada(const Musica *m)
{
    return m->silencio < 3;
}

void musica_bip(Musica *m)
{
    m->bip = 2;    /* 2 ticks = 67 ms */
}
