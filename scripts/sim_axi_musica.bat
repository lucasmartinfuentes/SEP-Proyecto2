@echo off
REM ==========================================================================
REM  Simula el IP axi_musica con sim\tb_axi_musica.vhd usando el simulador de
REM  Vivado (xsim), sin abrir la GUI. Doble clic. Los mensajes "OK" y "FALLA"
REM  salen en la consola. Archivos temporales en logs\sim\.
REM ==========================================================================
setlocal
set "XIL="
for %%D in (C:\Xilinx D:\Xilinx E:\Xilinx) do if not defined XIL if exist "%%D\Vivado\2020.1\bin\xvhdl.bat" set "XIL=%%D"
if not defined XIL ( echo No se encontro Vivado 2020.1. & pause & exit /b 1 )
set "B=%XIL%\Vivado\2020.1\bin"
set "R=%~dp0.."
if not exist "%R%\logs\sim" mkdir "%R%\logs\sim"
cd /d "%R%\logs\sim"
call "%B%\xvhdl.bat" "%R%\ip_repo\axi_musica_1.0\hdl\axi_musica_v1_0_S00_AXI.vhd" "%R%\ip_repo\axi_musica_1.0\hdl\axi_musica_v1_0.vhd" "%R%\sim\tb_axi_musica.vhd" || goto :fallo
call "%B%\xelab.bat" -debug typical tb_axi_musica -s tb_axi_musica_sim || goto :fallo
call "%B%\xsim.bat" tb_axi_musica_sim -R || goto :fallo
pause
exit /b 0
:fallo
echo Fallo la compilacion o la simulacion.
pause
exit /b 1
