/*
 * Copyright 2022 Robert Carey
 */

#include "stdio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "nvs_flash.h"

#include "wifi.h"
#include "channel.h"

static const char *TAG = "main";


void app_main(void)
{
    /* Put this at the start to turn all channels off as fast as possible.
       Will do this in hardware for the next revision. */
    channel_init();

    /* Needed for the wifi module */
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    wifi_init_sta(CONFIG_WIFI_SSID, CONFIG_WIFI_PASSWORD);

    for (;;)
    {
        ESP_LOGI(TAG, "Hello World!\n");
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}
