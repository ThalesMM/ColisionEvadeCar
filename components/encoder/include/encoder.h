#ifndef ENCODER
#define ENCODER

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "driver/pcnt.h"
#include "esp_log.h"

// Protótipos das funções
void setup_encoder(void);

// --- DEFINES DOS ENCODERS ---
#define ENCODER_A_GPIO GPIO_NUM_4
#define ENCODER_B_GPIO GPIO_NUM_19
#define PCNT_UNIT_A PCNT_UNIT_0
#define PCNT_UNIT_B PCNT_UNIT_1

#endif // ENCODER
