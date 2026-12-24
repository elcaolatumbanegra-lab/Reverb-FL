@echo off
cd /d "%~dp0"
cmake -S . -B build -A x64 || goto error
cmake --build build --config Release --target ReverbFL_VST3 --parallel || goto error
echo.
echo LISTO: build\ReverbFL_artefacts\Release\VST3\Reverb FL.vst3
pause
exit /b 0
:error
echo Hubo un error. Revisa el mensaje de arriba.
pause
exit /b 1
