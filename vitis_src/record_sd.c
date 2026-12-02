/* record_sd.c - record en la microSD (AC7)
 * basado en xilffs_polled_example.c de Xilinx (libreria xilffs / FatFs de ChaN) */
#include <stdio.h>
#include <stdlib.h>
#include "xstatus.h"
#include "xil_printf.h"
#include "ff.h"
#include "record_sd.h"

static FATFS fs;
static int hay_sd = 0;

int record_iniciar(void)
{
    if (f_mount(&fs, "0:/", 1) != FR_OK) {
        xil_printf("SD: no hay tarjeta\r\n");
        hay_sd = 0;
        return XST_FAILURE;
    }
    /* 1=FAT12 2=FAT16 3=FAT32 4=exFAT */
    xil_printf("SD ok, tipo %d\r\n", fs.fs_type);
    hay_sd = 1;
    return XST_SUCCESS;
}

int record_leer(u32 *record)
{
    FIL f;
    UINT n;
    char buf[12] = {0};

    if (!hay_sd) return XST_FAILURE;
    if (f_open(&f, "record.txt", FA_READ) != FR_OK) {
        *record = 0;    /* primera vez: no existe */
        return XST_SUCCESS;
    }
    f_read(&f, buf, sizeof(buf) - 1, &n);
    f_close(&f);
    *record = (u32)atoi(buf);
    return XST_SUCCESS;
}

int record_guardar(u32 record)
{
    FIL f;
    UINT n;
    char buf[12];
    int largo;

    if (!hay_sd) return XST_FAILURE;
    if (f_open(&f, "record.txt", FA_CREATE_ALWAYS | FA_WRITE) != FR_OK)
        return XST_FAILURE;
    largo = sprintf(buf, "%lu", (unsigned long)record);
    f_write(&f, buf, largo, &n);
    f_close(&f);
    return (n == (UINT)largo) ? XST_SUCCESS : XST_FAILURE;
}
