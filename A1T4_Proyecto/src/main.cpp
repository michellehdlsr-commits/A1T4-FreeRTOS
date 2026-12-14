#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <FastLED.h>

// Configuracion de la tira LED
#define NUM_LEDS 30
#define DATA_PIN PA7
#define BRIGHTNESS 64

CRGB leds[NUM_LEDS];

// Tarea 1: Animacion de arcoiris
void tareaAnimacion(void *parametros) {
    uint8_t tono = 0;
    TickType_t anterior = xTaskGetTickCount();

    for (;;) {
        fill_rainbow(leds, NUM_LEDS, tono, 8);
        FastLED.show();

        tono += 2;

        vTaskDelayUntil(&anterior, pdMS_TO_TICKS(40));
    }
}

// Tarea 2: Indicador de actividad
void tareaEstado(void *parametros) {
    for (;;) {
        digitalWrite(LED_BUILTIN, HIGH);
        vTaskDelay(pdMS_TO_TICKS(500));

        digitalWrite(LED_BUILTIN, LOW);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void setup() {
    pinMode(LED_BUILTIN, OUTPUT);

    FastLED.addLeds<WS2812B, DATA_PIN, GRB>(
        leds, NUM_LEDS
    );

    FastLED.setBrightness(BRIGHTNESS);

    // Creacion de tareas de FreeRTOS
    xTaskCreate(
        tareaAnimacion,
        "Animacion",
        256,
        NULL,
        2,
        NULL
    );

    xTaskCreate(
        tareaEstado,
        "Estado",
        128,
        NULL,
        1,
        NULL
    );

    // Inicio del planificador
    vTaskStartScheduler();
}

void loop() {
    // Las tareas son gestionadas por FreeRTOS
}
