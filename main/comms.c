/*
 * Copyright 2022 Robert Carey
 */

#include "esp_log.h"
#include "esp_err.h"
#include "nvs_flash.h"
#include "esp_event.h"

#include "comms.h"
#include "wifi.h"
#include "http_server.h"

static const char *TAG = "comms";

void comms_init(void)
{
    ESP_LOGI(TAG, "Initialise nvs_flash");
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    ESP_LOGI(TAG, "Create default event loop");
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    ESP_LOGI(TAG, "Initialise http_sever");
    http_server_init();

    ESP_LOGI(TAG, "Initialise wifi");
    wifi_init_sta(CONFIG_WIFI_SSID, CONFIG_WIFI_PASSWORD);
}
