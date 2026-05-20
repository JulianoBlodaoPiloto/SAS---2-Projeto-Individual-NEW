#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"

// Definição dos botões
#define BOTAO_OHM   12
#define BOTAO_BASIC 13

// Funções da Lei de Ohm
float calcular_tensao(float I, float R) { return I * R; }
float calcular_corrente(float V, float R) { return V / R; }
float calcular_resistencia(float V, float I) { return V / I; }

// Funções da calculadora básica
float soma(float a, float b) { return a + b; }
float subtracao(float a, float b) { return a - b; }
float multiplicacao(float a, float b) { return a * b; }
float divisao(float a, float b) { return b != 0 ? a / b : 0; }

// Configuração dos GPIOs
void setup_gpio(int pin) {
    gpio_reset_pin(pin);
    gpio_set_direction(pin, GPIO_MODE_INPUT);
    gpio_set_pull_mode(pin, GPIO_PULLUP_ONLY);
}

// Função simulada para exibir no display
void display_write(const char *msg) {
    ESP_LOGI("DISPLAY", "%s", msg);
}

void mostrar_menu() {
    display_write("Selecione o modo:");
    display_write("1: Lei de Ohm");
    display_write("2: Calculadora");
}

void app_main() {
    setup_gpio(BOTAO_OHM);
    setup_gpio(BOTAO_BASIC);

    mostrar_menu();

    while (true) {
        int ohm_pressed   = !gpio_get_level(BOTAO_OHM);
        int basic_pressed = !gpio_get_level(BOTAO_BASIC);

        if (ohm_pressed) {
            display_write("Modo: Lei de Ohm");
            float V = calcular_tensao(2.0, 10.0);
            char buffer[64];
            sprintf(buffer, "V=%.2f V", V);
            display_write(buffer);
        }

        if (basic_pressed) {
            display_write("Modo: Calculadora Basica");
            float resultado = soma(5.0, 3.0);
            char buffer[64];
            sprintf(buffer, "5+3=%.2f", resultado);
            display_write(buffer);
        }

        vTaskDelay(500 / portTICK_PERIOD_MS);
    }
}
