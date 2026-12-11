# A1T4 - Animación LED con FreeRTOS

Proyecto académico para Blue Pill STM32F103C8T6, STM32duino y 30 LEDs WS2812B. Se interpreta freeLED como FastLED y WS2818B como WS2812B; confirmar con el docente.

## Compilar
Instalar VS Code y la extensión PlatformIO IDE. Abrir esta carpeta (la que contiene platformio.ini). Pulsar Build o ejecutar `pio run` en la terminal de PlatformIO. No requiere tarjeta para compilar. Las dependencias se descargan automáticamente. Compilación y montaje no verificados en este entorno.

## Conexión propuesta
PA7 a DIN mediante adaptador lógico 3.3 V a 5 V (74AHCT125) y resistencia de 330 ohmios. Fuente externa regulada de 5 V para la tira, con tierra común con la tarjeta. No alimentar la tira desde un GPIO. LED integrado PC13 activo en bajo.

## GitHub
Crear un repositorio vacío llamado A1T4-FreeRTOS. Desde esta carpeta ejecutar:

```sh
git init
git add .
git commit -m "Practica A1T4 FreeRTOS"
git branch -M main
git remote add origin https://github.com/TU_USUARIO/A1T4-FreeRTOS.git
git push -u origin main
```
Sustituir TU_USUARIO y autenticar con GitHub. También se pueden subir los archivos desde la interfaz web. El repositorio no se ha publicado todavía.
