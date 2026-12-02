@echo off
REM ==========================================================================
REM  AC4: graba boot\BOOT.bin (FSBL + bitstream + app) en la QSPI de la Zybo.
REM  Antes: JP5 en JTAG y la placa conectada. Despues: apagar, JP5 en QSPI,
REM  encender sin el PC -> el juego parte solo. (como en AYUD08)
REM  BOOT.bin se rehace con:  bootgen -image P2.bif -arch zynq -o BOOT.bin -w on
REM ==========================================================================
setlocal
set "XIL="
for %%D in (C:\Xilinx D:\Xilinx E:\Xilinx) do if not defined XIL if exist "%%D\Vitis\2020.1\bin\program_flash.bat" set "XIL=%%D"
if not defined XIL ( echo No se encontro Vitis 2020.1. & pause & exit /b 1 )
cd /d "%~dp0"
call "%XIL%\Vitis\2020.1\bin\program_flash.bat" -f BOOT.bin -offset 0 -flash_type qspi-x4-single -fsbl ..\vitis\P2_plat\export\P2_plat\sw\P2_plat\boot\fsbl.elf
pause
