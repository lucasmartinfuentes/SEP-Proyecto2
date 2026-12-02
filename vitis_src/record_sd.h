/* record_sd.h - record en la microSD (AC7) */
#ifndef RECORD_SD_H
#define RECORD_SD_H

#include "xil_types.h"

int record_iniciar(void);          /* monta la SD, XST_SUCCESS si hay tarjeta */
int record_leer(u32 *record);      /* lee record.txt */
int record_guardar(u32 record);    /* escribe record.txt */

#endif
