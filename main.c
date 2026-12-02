#include <stdio.h>
#include <math.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/ledc.h"
#include "esp_adc/adc_oneshot.h"

// Pines del LED RGB
#define PIN_RED     12
#define PIN_GREEN   13
#define PIN_BLUE    14

// Canal ADC para GPIO 4 en ESP32-S3 (ADC1_CHANNEL_3)
#define POT_ADC_CHANNEL ADC_CHANNEL_3

// Configuración PWM (LEDC)
#define LEDC_MODE       LEDC_LOW_SPEED_MODE
#define LEDC_TIMER      LEDC_TIMER_0
#define LEDC_RES        LEDC_TIMER_8_BIT // Valores de 0 a 255
#define LEDC_FREQ       5000             // 5 kHz

// Convierte un tono (Hue: 0 a 360 grados) a valores RGB (0 a 255)
static void hsv_to_rgb(float hue, uint8_t *r, uint8_t *g, uint8_t *b) {
    float c = 1.0f;
    float x = c * (1.0f - fabsf(fmodf(hue / 60.0f, 2.0f) - 1.0f));
    float r_f = 0, g_f = 0, b_f = 0;

    if (hue < 60.0f) {
        r_f = c; g_f = x; b_f = 0;
    } else if (hue < 120.0f) {
        r_f = x; g_f = c; b_f = 0;
    } else if (hue < 180.0f) {
        r_f = 0; g_f = c; b_f = x;
    } else if (hue < 240.0f) {
        r_f = 0; g_f = x; b_f = c;
    } else if (hue < 300.0f) {
        r_f = x; g_f = 0; b_f = c;
    } else {
        r_f = c; g_f = 0; b_f = x;
    }

    *r = (uint8_t)(r_f * 255.0f);
    *g = (uint8_t)(g_f * 255.0f);
    *b = (uint8_t)(b_f * 255.0f);
}

// Configura el temporizador y los 3 canales PWM
static void init_rgb_pwm(void) {
    ledc_timer_config_t ledc_timer = {
        .speed_mode       = LEDC_MODE,
        .timer_num        = LEDC_TIMER,
        .duty_resolution  = LEDC_RES,
        .freq_hz          = LEDC_FREQ,
        .clk_cfg          = LEDC_AUTO_CLK
    };
    ledc_timer_config(&ledc_timer);

    int pins[3] = {PIN_RED, PIN_GREEN, PIN_BLUE};
    ledc_channel_t channels[3] = {LEDC_CHANNEL_0, LEDC_CHANNEL_1, LEDC_CHANNEL_2};

    for (int i = 0; i < 3; i++) {
        ledc_channel_config_t ledc_channel = {
            .speed_mode     = LEDC_MODE,
            .channel        = channels[i],
            .timer_sel      = LEDC_TIMER,
            .intr_type      = LEDC_INTR_DISABLE,
            .gpio_num       = pins[i],
            .duty           = 0,
            .hpoint         = 0
        };
        ledc_channel_config(&ledc_channel);
    }
}

static void set_rgb_color(uint8_t r, uint8_t g, uint8_t b) {
    ledc_set_duty(LEDC_MODE, LEDC_CHANNEL_0, r);
    ledc_update_duty(LEDC_MODE, LEDC_CHANNEL_0);

    ledc_set_duty(LEDC_MODE, LEDC_CHANNEL_1, g);
    ledc_update_duty(LEDC_MODE, LEDC_CHANNEL_1);

    ledc_set_duty(LEDC_MODE, LEDC_CHANNEL_2, b);
    ledc_update_duty(LEDC_MODE, LEDC_CHANNEL_2);
}

void app_main(void) {
    // 1. Inicializar PWM para el LED RGB
    init_rgb_pwm();

    // 2. Inicializar ADC1 en modo Oneshot
    adc_oneshot_unit_handle_t adc1_handle;
    adc_oneshot_unit_init_cfg_t init_config = {
        .unit_id = ADC_UNIT_1,
    };
    adc_oneshot_new_unit(&init_config, &adc1_handle);

    adc_oneshot_chan_cfg_t config = {
        .bitwidth = ADC_BITWIDTH_12, // Lectura de 0 a 4095
        .atten = ADC_ATTEN_DB_12,    // Rango completo hasta ~3.3V
    };
    adc_oneshot_config_channel(adc1_handle, POT_ADC_CHANNEL, &config);

    int adc_raw = 0;
    uint8_t r, g, b;

    while (1) {
        // Leer potenciómetro (0 - 4095)
        adc_oneshot_read(adc1_handle, POT_ADC_CHANNEL, &adc_raw);

        // Mapear el valor a un ángulo de color (0° a 360°)
        float hue = ((float)adc_raw / 4095.0f) * 360.0f;

        // Calcular RGB y actualizar el LED
        hsv_to_rgb(hue, &r, &g, &b);
        set_rgb_color(r, g, b);

        // Pequeña pausa para estabilidad (20 ms)
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}
