@echo off
title Clasificador de Residuos + Radar
cd /d "C:\Users\val\Desktop\ProyectoLFP\clasificador_radar"
echo Verificando dependencias...
python -m pip install -r requirements.txt
echo.
echo Iniciando el programa...
python clasificador.py
pause
