#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <FastLED.h>

constexpr uint16_t NUM_LEDS = 30;
constexpr uint8_t BRIGHTNESS = 64;
#define DATA_PIN PA7
CRGB leds[NUM_LEDS];

// Tarea periodica: desplaza el arcoiris cada 40 ms.
void tareaAnimacion(void *) {
    uint8_t tono = 0;
    TickType_t anterior = xTaskGetTickCount();
    for (;;) {
        fill_rainbow(leds, NUM_LEDS, tono, 8);
        FastLED.show();
        tono += 2;
        vTaskDelayUntil(&anterior, pdMS_TO_TICKS(40));
    }
}

// Tarea independiente: indicador de actividad del sistema.
void tareaEstado(void *) {
    for (;;) {
        digitalWrite(LED_BUILTIN, LOW);
        vTaskDelay(pdMS_TO_TICKS(500));
        digitalWrite(LED_BUILTIN, HIGH);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void setup() {
    pinMode(LED_BUILTIN, OUTPUT);
    digitalWrite(LED_BUILTIN, HIGH);
    FastLED.addLeds<WS2812B, DATA_PIN, GRB>(leds, NUM_LEDS);
    FastLED.setBrightness(BRIGHTNESS);
    FastLED.clear(true);
    BaseType_t a = xTaskCreate(tareaAnimacion, "RGB", 256,
                               nullptr, 2, nullptr);
    BaseType_t b = xTaskCreate(tareaEstado, "Estado", 128,
                               nullptr, 1, nullptr);
    if (a == pdPASS && b == pdPASS) {
        vTaskStartScheduler();
    }
    // Si falla la creacion o el planificador retorna, indica error.
    digitalWrite(LED_BUILTIN, LOW);
    for (;;) {}
}

void loop() {} // Las tareas de FreeRTOS controlan la ejecucion.
