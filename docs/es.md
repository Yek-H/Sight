# Sight para Windows x64

![Muestra ampliada 16 veces](marker.svg)

[Descargar la última versión](https://github.com/Yek-H/Sight/releases/latest) · [Code signing policy](../SIGNING.md)

Extrae el ZIP y abre `Sight.exe`. En el centro del monitor principal verás una mira redonda de **4 píxeles de diámetro**. Conserva el centro verde de 2 × 2 píxeles y el borde negro. Las cuatro esquinas son transparentes.

La [versión cuadrada v0.1.3](https://github.com/Yek-H/Sight/releases/tag/v0.1.3) sigue disponible. Si tienes una versión abierta, ciérrala antes de iniciar la otra.

**Para cerrar el marcador, vuelve a abrir Sight.exe.** No reserva ninguna tecla.
Para quitarlo, ciérralo y borra los archivos extraídos. No requiere instalación, servicios ni permisos de administrador.

## Verificar la descarga

La versión v0.1.4 incluye una atestación de GitHub que vincula el ejecutable y el ZIP con la compilación. También publicamos una firma externa de Sigstore Cosign para cada archivo. Windows puede mostrar «Editor desconocido» porque el ejecutable carece de firma Authenticode.

Antes de ejecutar Sight, abre PowerShell en la carpeta de descarga y usa [GitHub CLI](https://cli.github.com/) con la sesión iniciada. Para comprobar el ejecutable, extráelo en esa misma carpeta.

```powershell
gh attestation verify .\Sight-v0.1.4-win-x64.zip -R Yek-H/Sight --signer-workflow Yek-H/Sight/.github/workflows/windows.yml --source-ref refs/heads/main
gh attestation verify .\Sight.exe -R Yek-H/Sight --signer-workflow Yek-H/Sight/.github/workflows/windows.yml --source-ref refs/heads/main
```

Las notas de cada versión incluyen el identificador del commit para comprobar la versión exacta. Si falla la verificación, espera a resolver el problema antes de abrir el archivo. Consulta las [instrucciones para Cosign](../SIGNING.md).

## Pantalla completa

Sight utiliza una ventana de escritorio que deja pasar los clics. Puedes probarlo manteniendo la opción de pantalla completa del juego y las optimizaciones de pantalla completa de Windows activadas. Si el juego controla la pantalla en modo exclusivo real, es posible que no se vea. [Microsoft explica cómo distinguir estos modos](https://devblogs.microsoft.com/directx/demystifying-full-screen-optimizations/).

Sight es independiente de HudSight. Su [guía de Simple Overlay](https://hudsight.com/support/simple-overlay-crosshair-overlay/) describe también un modo extendido con permisos de administrador. Sight no incluye ese modo y no requiere elevar permisos.
