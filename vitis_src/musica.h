/* musica.h - manejo del IP axi_musica (AO3, AC6) */
#ifndef MUSICA_H
#define MUSICA_H

#include "xil_types.h"

/* registros del IP */
#define MUS_CTRL     0x00   /* bit 0 = EN */
#define MUS_PERIODO  0x04   /* ciclos de 100 MHz por periodo de la nota */
#define MUS_VOLUMEN  0x08   /* 0 fuerte ... 3 suave */
#define MUS_ID       0x0C   /* solo lectura */
#define MUS_ID_OK    0x50320009

/* canciones */
#define CANCION_MENU   0   /* 0 y 1: se elige por UART */
#define CANCION_MENU2  1
#define CANCION_NOCHE  2   /* menu de noche */
#define CANCION_FIN    3
#define CANCION_NADA   4   /* jugando: solo bips */

typedef struct {
    u32 base;         /* direccion del IP */
    u8  volumen;      /* 0-3 */
    u8  tempo;        /* ticks (33 ms) por nota */
    u8  cancion;      /* la que suena */
    u8  nota;         /* posicion en la cancion */
    u8  cuenta;       /* ticks que lleva la nota */
    u8  bip;          /* ticks que quedan de bip */
    u8  silencio;     /* ticks seguidos sin sonar */
} Musica;

int  musica_init(Musica *m, u32 base);
void musica_pedir_config_uart(Musica *m);
void musica_poner(Musica *m, u8 cancion);
void musica_tick(Musica *m);
void musica_bip(Musica *m);
int  musica_ocupada(const Musica *m);

#endif
