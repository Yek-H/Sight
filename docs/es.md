# Sight para Windows x64

![Muestra ampliada 16 veces](marker.svg)

[Descargar la última versión](https://github.com/Yek-H/Sight/releases/latest)

Extrae el ZIP y abre `Sight.exe`. En el centro del monitor principal verás una mira redonda de **4 píxeles de diámetro**. Conserva el centro verde de 2 × 2 píxeles y el borde negro. La versión en desarrollo suaviza el contorno con un 91 % de opacidad en los lados y un 31 % en las esquinas.

La [versión cuadrada v0.1.3](https://github.com/Yek-H/Sight/releases/tag/v0.1.3) sigue disponible. Si tienes una versión abierta, ciérrala antes de iniciar la otra.

**Para cerrar el marcador, vuelve a abrir Sight.exe.** No reserva ninguna tecla.
Para quitarlo, ciérralo y borra los archivos extraídos. No requiere instalación, servicios ni permisos de administrador.

## Verificar la descarga

Descarga `SHA256SUMS.txt` de la misma versión. En PowerShell ejecuta `Get-FileHash .\Sight.exe -Algorithm SHA256` en la carpeta del ejecutable y compara el resultado con la entrada de `Sight.exe`. Si los valores difieren, no abras el archivo.

## Pantalla completa

Sight utiliza una ventana de escritorio que deja pasar los clics. Puedes probarlo manteniendo la opción de pantalla completa del juego y las optimizaciones de pantalla completa de Windows activadas. Si el juego controla la pantalla en modo exclusivo real, es posible que no se vea. [Microsoft explica cómo distinguir estos modos](https://devblogs.microsoft.com/directx/demystifying-full-screen-optimizations/).

Sight es independiente de HudSight. Su [guía de Simple Overlay](https://hudsight.com/support/simple-overlay-crosshair-overlay/) describe también un modo extendido con permisos de administrador. Sight no incluye ese modo y no requiere elevar permisos.
