#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_adc/adc_oneshot.h"
#include <stdio.h>
#include <math.h>
#include "common.h"

static double pressure;
adc_oneshot_unit_handle_t adc1;

void cuppySetup(void) {
    adc_oneshot_unit_init_cfg_t unit_cfg = {
        .unit_id = ADC_UNIT_1,
        .ulp_mode = ADC_ULP_MODE_DISABLE,
    };

    ESP_ERROR_CHECK(adc_oneshot_new_unit(&unit_cfg, &adc1));
    adc_oneshot_chan_cfg_t config = {
        .bitwidth = ADC_BITWIDTH_DEFAULT,
        .atten = ADC_ATTEN_DB_12,
    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1, ADC_CHANNEL_0, &config));
    
}

double getCuppy(void) { return pressure; }

void readCuppy(void) {
    int raw;
    double calcVar;
    ESP_ERROR_CHECK(adc_oneshot_read(adc1, ADC_CHANNEL_0, &raw));
    calcVar = (raw * 3.3)/4096;
    calcVar = 1650/((3.3/calcVar)-1);
    calcVar = pow((271.0/calcVar), (1/0.69));
    pressure = calcVar*1000;
}





