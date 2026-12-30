# Sight para Windows x64

![Muestra ampliada 16 veces](marker.svg)

[Descargar la última versión](https://github.com/Yek-H/Sight/releases/latest) · [Code signing policy](../SIGNING.md)

Extrae el ZIP y abre `Sight.exe`. Verás un cuadrado negro de 4 × 4 píxeles con el centro verde de 2 × 2 en el monitor principal.
Las líneas de guía de un editor no forman parte del dibujo. La primera versión se distribuye sin firma.

| Teclas de la fila superior | Función |
| --- | --- |
| Ctrl + Mayús + 7 | Cambia el centro verde entre 2, 4 y 6 píxeles por lado |
| Ctrl + Mayús + 8 | Oculta o muestra el cuadrado |
| Ctrl + Mayús + 9 | Cierra Sight |

El borde siempre mide un píxel. Si un atajo está ocupado, cierra la otra instancia o libera esa combinación.
Para quitar Sight, ciérralo y borra los archivos extraídos. No requiere instalación, servicios ni permisos de administrador.

Sight lee el tamaño actual del monitor y se centra automáticamente sin cambiar la resolución ni los Hz. La pantalla completa exclusiva puede ocultar la ventana. Consulta las reglas de cada juego antes de usarla.

## Pantalla completa

Sight utiliza una ventana de escritorio que deja pasar los clics. Puedes probarlo manteniendo la opción de pantalla completa del juego y las optimizaciones de pantalla completa de Windows activadas. Si el juego controla la pantalla en modo exclusivo real, es posible que no se vea. [Microsoft explica cómo distinguir estos modos](https://devblogs.microsoft.com/directx/demystifying-full-screen-optimizations/).

Sight es independiente de HudSight. Su [guía de Simple Overlay](https://hudsight.com/support/simple-overlay-crosshair-overlay/) describe también un modo extendido con permisos de administrador. Sight no incluye ese modo y no requiere elevar permisos.
