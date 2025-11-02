#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "ultrasonico.h"
#include "motor.h"
#include "control.h"
#include "buzzLed.h"

static const char *TAG = "MAIN";

void app_main(void)
{
    ESP_LOGI(TAG, "Iniciando o sistema do carro...");

    // 1. Inicializar os sensores ultrassônicos
    if (ultrasonic_setup() != ESP_OK)
    {
        ESP_LOGE(TAG, "Falha ao inicializar sensores ultrassônicos!");
        return;
    }
    ESP_LOGI(TAG, "Sensores ultrassônicos inicializados");

    // 2. Inicializar os motores
    if (setup_hardware() != ESP_OK)
    {
        ESP_LOGE(TAG, "Falha ao inicializar motores!");
        return;
    }
    ESP_LOGI(TAG, "Motores inicializados");

    // 3. Inicializar o LED de feedback
    if (feedback_init() != ESP_OK)
    {
        ESP_LOGE(TAG, "Falha ao inicializar LED de feedback!");
        return;
    }
    ESP_LOGI(TAG, "LED de feedback inicializado");

    // 4. Inicializar os semáforos do controle
    if (init_control_ipc() != ESP_OK)
    {
        ESP_LOGE(TAG, "Falha ao inicializar semáforos!");
        return;
    }
    ESP_LOGI(TAG, "Semáforos inicializados");

    // 5. Criar as tasks
    if (start_sensor_task() != ESP_OK)
    {
        ESP_LOGE(TAG, "Falha ao iniciar sensor_task!");
        return;
    }

    if (start_control_task() != ESP_OK)
    {
        ESP_LOGE(TAG, "Falha ao iniciar control_task!");
        return;
    }

    // (Opcional) Task de teste RL
    // if (start_RL_task() != ESP_OK) {
    //     ESP_LOGE(TAG, "Falha ao iniciar RL_task!");
    // }

    ESP_LOGI(TAG, "Todas as tasks iniciadas com sucesso!");
    ESP_LOGI(TAG, "Carro pronto para navegar autonomamente!");

    // NUNCA COLOQUE vTaskDelay ou loop aqui!
    // As tasks rodam em paralelo
}