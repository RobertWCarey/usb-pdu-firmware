/*
 * Copyright 2022 Robert Carey
 */

#include "esp_err.h"
#include "esp_event.h"
#include "esp_log.h"

#include "comms.h"
#include "http_server.h"
#include "wifi.h"

static const char *TAG = "comms";

void comms_init(void)
{
    ESP_LOGI(TAG, "Create default event loop");
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    ESP_LOGI(TAG, "Initialise http_sever");
    http_server_init();

    ESP_LOGI(TAG, "Initialise wifi");
    wifi_init_sta(CONFIG_WIFI_SSID, CONFIG_WIFI_PASSWORD);
}
