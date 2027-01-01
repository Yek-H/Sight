# Sight para Windows x64

![Muestra ampliada 16 veces](marker.svg)

[Compilaciones para Windows x64](https://github.com/Yek-H/Sight/actions/workflows/windows.yml?query=branch%3Amarker-3x5)

Inicia sesión en GitHub, abre una compilación exitosa de la mira de 3 × 5 y descarga el archivo `Sight-v0.1.6-files`.

Extrae el ZIP y abre `Sight.exe`. La mira mide **3 píxeles de ancho por 5 de alto**. Tiene el centro verde y un borde negro suavizado. Si estiras todo el escritorio horizontalmente por un factor de 1,6, la mira se verá casi circular (4,8 × 5 píxeles). Sight no cambia la resolución ni aplica el estiramiento.

También puedes usar la [mira circular de 4 × 4 de la v0.1.5](https://github.com/Yek-H/Sight/releases/tag/v0.1.5) o la [mira cuadrada de la v0.1.3](https://github.com/Yek-H/Sight/releases/tag/v0.1.3). Cierra la versión en uso antes de abrir otra.

**Para cerrar el marcador, vuelve a abrir Sight.exe.** No reserva ninguna tecla.
Para quitarlo, ciérralo y borra los archivos extraídos. No requiere instalación, servicios ni permisos de administrador.

## Verificar la descarga

Usa el archivo `SHA256SUMS.txt` incluido en la descarga. En PowerShell ejecuta `Get-FileHash .\Sight.exe -Algorithm SHA256` en la carpeta del ejecutable y compara el resultado con la entrada de `Sight.exe`. Si los valores difieren, no abras el archivo.

## Pantalla completa

Sight utiliza una ventana de escritorio que deja pasar los clics. Puedes probarlo manteniendo la opción de pantalla completa del juego y las optimizaciones de pantalla completa de Windows activadas. Si el juego controla la pantalla en modo exclusivo real, es posible que no se vea. [Microsoft explica cómo distinguir estos modos](https://devblogs.microsoft.com/directx/demystifying-full-screen-optimizations/).

Sight es independiente de HudSight. Su [guía de Simple Overlay](https://hudsight.com/support/simple-overlay-crosshair-overlay/) describe también un modo extendido con permisos de administrador. Sight no incluye ese modo y no requiere elevar permisos.
