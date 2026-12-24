# Reverb FL

## Obtener el VST3 sin instalar herramientas (GitHub)
1. Crea un repositorio en github.com y sube TODO el contenido de esta carpeta, incluida `.github` (es facil con GitHub Desktop).
2. Abre la pestana **Actions** > **VST3 Windows** (si no arranca sola, pulsa **Run workflow**).
3. Al terminar en verde, descarga el artefacto **ReverbFL-VST3-Windows** y descomprimelo.

## Compilar en tu PC
Instala Visual Studio 2022 ("Desarrollo para el escritorio con C++"), CMake y Git. Luego doble clic en `compilar_windows.bat`
(la primera vez descarga JUCE 8.0.6).

## Instalar
Copia la carpeta `Reverb FL.vst3` a `C:\Program Files\Common Files\VST3\`.
- FL Studio: Options > Manage plugins > Find installed plugins.
- Cubase: Studio > VST Plug-in Manager > volver a escanear.

## Uso
- Perillas: arrastrar; doble clic vuelve al valor de Hall Bright.
- Lista de presets: rueda del mouse para ver los 25 y los tuyos.
- Disquete: guarda tu preset en `%APPDATA%\ReverbFL\Presets`.
- Engranaje: Size, Width, Gate y tamano de ventana.

## Licencia
JUCE se usa bajo AGPLv3 o licencia comercial: revisa juce.com antes de vender o distribuir el plugin.
