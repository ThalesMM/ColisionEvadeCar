#include "encoder.h"

static const char *TAG = "ENCODER";

void setup_encoder(void)
{
    // --- NOVO: Configuração dos Encoders (PCNT) ---
    pcnt_config_t pcnt_config = {
        .pulse_gpio_num = ENCODER_A_GPIO,
        .ctrl_gpio_num = PCNT_PIN_NOT_USED,
        .channel = PCNT_CHANNEL_0,
        .unit = PCNT_UNIT_A,
        .pos_mode = PCNT_COUNT_INC,
        .neg_mode = PCNT_COUNT_DIS,
        .lctrl_mode = PCNT_MODE_KEEP,
        .hctrl_mode = PCNT_MODE_KEEP,
        .counter_h_lim = 32767,
        .counter_l_lim = -32768,
    };
    pcnt_unit_config(&pcnt_config);

    // Configura o segundo encoder na outra unidade PCNT
    pcnt_config.pulse_gpio_num = ENCODER_B_GPIO;
    pcnt_config.unit = PCNT_UNIT_B;
    pcnt_unit_config(&pcnt_config);

    // Inicia os contadores de pulso
    pcnt_counter_pause(PCNT_UNIT_A);
    pcnt_counter_clear(PCNT_UNIT_A);
    pcnt_counter_resume(PCNT_UNIT_A);

    pcnt_counter_pause(PCNT_UNIT_B);
    pcnt_counter_clear(PCNT_UNIT_B);
    pcnt_counter_resume(PCNT_UNIT_B);

    ESP_LOGI(TAG, "Hardware inicializado (Encoders).");
}