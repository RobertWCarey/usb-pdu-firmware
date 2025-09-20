/*
 * Copyright 2022 Robert Carey
 */

#include <stdint.h>
#include <stdio.h>

#include "esp_err.h"
#include "esp_log.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "nvs_flash.h"

#include "channel.h"
#include "comms.h"

static const char *TAG = "main";

/** NVS namespace for the factory-reset boot counter. */
#define FACTORY_NVS_NAMESPACE "factory"

/** NVS key for the short-uptime boot counter. */
#define FACTORY_COUNT_KEY "rst_count"

/** Threshold of short-uptime boots that triggers a factory reset. */
#define FACTORY_RESET_BOOT_THRESHOLD 3

/**
 * Uptime window (milliseconds) that qualifies a boot as "long". I.e. it is assumed if the
 * application lasted this long we are not trying to perform a factory reset.
 */
#define FACTORY_BOOT_SURVIVAL_MS 10000

/**
 * Timer callback runs once the application has survived for @c FACTORY_BOOT_SURVIVAL_MS. It
 * writes zero to the boot counter in NVS to indicate a long running boot (i.e. not trying to
 * factory reset).
 *
 * @param arg Unused user argument passed by the esp_timer service.
 */
static void survival_timer_callback(void *arg)
{
    nvs_handle_t nvs_handle;
    ESP_ERROR_CHECK(nvs_open(FACTORY_NVS_NAMESPACE, NVS_READWRITE, &nvs_handle));

    ESP_ERROR_CHECK(nvs_set_u32(nvs_handle, FACTORY_COUNT_KEY, 0));

    nvs_close(nvs_handle);
}

/**
 * Check boot-loop counter and perform a factory reset if required.
 *
 * This function opens NVS, reads the short-uptime boot counter, and increments it. If the counter
 * reaches @c FACTORY_RESET_BOOT_THRESHOLD, it erases NVS and calls @c esp_restart(). If the
 * threshold is not met, it arms a one-shot timer that clears the counter after
 * @c FACTORY_BOOT_SURVIVAL_MS to mark the boot as successful. This is mainly to deal with the fact
 * that there is no button present on the board.
 */
static void factory_reset_check(void)
{
    nvs_handle_t nvs_handle;
    ESP_ERROR_CHECK(nvs_open(FACTORY_NVS_NAMESPACE, NVS_READWRITE, &nvs_handle));

    uint32_t short_runtime_count = 0;
    esp_err_t err = nvs_get_u32(nvs_handle, FACTORY_COUNT_KEY, &short_runtime_count);
    if (err == ESP_ERR_NVS_NOT_FOUND)
    {
        short_runtime_count = 0;
    }
    else
    {
        ESP_ERROR_CHECK(err);
    }

    short_runtime_count++;
    ESP_ERROR_CHECK(nvs_set_u32(nvs_handle, FACTORY_COUNT_KEY, short_runtime_count));
    nvs_commit(nvs_handle);

    ESP_LOGI(TAG, "Factory short runtime count %lu", short_runtime_count);
    if (short_runtime_count >= FACTORY_RESET_BOOT_THRESHOLD)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        esp_restart();
    }

    nvs_close(nvs_handle);

    static esp_timer_handle_t survival_timer;
    const esp_timer_create_args_t tcfg = {
        .callback = &survival_timer_callback, .arg = NULL, .name = "survival_10s"};
    ESP_ERROR_CHECK(esp_timer_create(&tcfg, &survival_timer));
    ESP_ERROR_CHECK(esp_timer_start_once(survival_timer, FACTORY_BOOT_SURVIVAL_MS * 1000ULL));
}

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

    /* Do this first so that the channels are put into there intended states as fast as possible.
     * This is done because the HW is configured such that all the channels turn on at boot.
     * Ideally, this would not be the case.*/
    channel_init();

    factory_reset_check();

    comms_init();
}
