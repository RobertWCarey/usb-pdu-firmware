/*
 * Copyright 2022 Robert Carey
 */

#include <stdio.h>

#include "esp_log.h"
#include "nvs_flash.h"

#include "channel.h"
#include "comms.h"

static const char *TAG = "main";

void app_main(void)
{
    ESP_LOGI(TAG, "Initialise nvs_flash");
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    /* Put this at the start to turn all channels off as fast as possible.
       Will do this in hardware for the next revision. */
    channel_init();

    comms_init();
}
