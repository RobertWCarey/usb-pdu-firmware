/*
 * Copyright 2022 Robert Carey
 */

#include "driver/gpio.h"
#include "esp_err.h"
#include "esp_log.h"
#include "nvs_flash.h"

#include "bsp.h"
#include "channel.h"

static const char *TAG = "channel";

#define CHANNELS_PIN_SEL                                                      \
    ((1ULL << CHANNEL_1_EN) | (1ULL << CHANNEL_2_EN) | (1ULL << CHANNEL_3_EN) \
     | (1ULL << CHANNEL_4_EN))

#define CHANNEL_NVS_NAMESPACE "channel"
#define CHANNEL_STATE_KEY "state"

#define HIGH 1
#define LOW 0

static struct channel_data
{
    /** Handle for the channel data namespace in NVS. */
    nvs_handle_t nvs_handle;
    /** Bitmap of channel state. */
    uint32_t state;
} channel_data;

static uint32_t get_gpio_num(enum channels channel)
{
    switch (channel)
    {
    case CH_1:
        return CHANNEL_1_EN;
    case CH_2:
        return CHANNEL_2_EN;
    case CH_3:
        return CHANNEL_3_EN;
    case CH_4:
        return CHANNEL_4_EN;
    default:
        return CHANNEL_1_EN;
    }

    // We shouldn't reach this point
    return CHANNEL_1_EN;
}

static void channel_update_state(void)
{
    esp_err_t err;

    ESP_LOGI(TAG, "Update to new channel state 0x%lx", channel_data.state);
    err = nvs_set_u32(channel_data.nvs_handle, CHANNEL_STATE_KEY, channel_data.state);
    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "Error (%s) Failed to write channel state to NVS", esp_err_to_name(err));
    }

    err = nvs_commit(channel_data.nvs_handle);
    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "Failed to commit NVS changes!");
    }

    for (uint8_t channel = 0; channel < CH_NUM; channel++)
    {
        if (channel_data.state & (1ul << channel))
        {
            ESP_LOGI(TAG, "Turn on channel %d", channel);
            gpio_set_level(get_gpio_num(channel), HIGH);
        }
        else
        {
            ESP_LOGI(TAG, "Turn off channel %d", channel);
            gpio_set_level(get_gpio_num(channel), LOW);
        }
    }
}

void channel_init(void)
{
    gpio_config_t io_conf = {0};
    io_conf.intr_type = GPIO_INTR_DISABLE;
    io_conf.mode = GPIO_MODE_OUTPUT;
    io_conf.pin_bit_mask = CHANNELS_PIN_SEL;
    io_conf.pull_down_en = 1;
    io_conf.pull_up_en = 0;
    gpio_config(&io_conf);

    esp_err_t err;
    ESP_LOGI(TAG, "\nOpening Non-Volatile Storage (NVS) handle...");
    err = nvs_open(CHANNEL_NVS_NAMESPACE, NVS_READWRITE, &channel_data.nvs_handle);
    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "Error (%s) opening NVS handle!", esp_err_to_name(err));
        return;
    }

    err = nvs_get_u32(channel_data.nvs_handle, CHANNEL_STATE_KEY, &channel_data.state);
    if (err == ESP_ERR_NVS_NOT_FOUND)
    {
        /* First time through add key. */
        channel_data.state = 0;
    }
    else if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "Error (%s) reading!", esp_err_to_name(err));
    }

    channel_update_state();
}

void channel_turn_on(enum channels channel)
{
    channel_data.state |= (1ul << channel);
    channel_update_state();
}

void channel_turn_off(enum channels channel)
{
    channel_data.state &= ~(1ul << channel);
    channel_update_state();
}

void channel_turn_on_all(void)
{
    for (int i = 0; i < CH_NUM; i++)
    {
        channel_data.state &= (1ul << i);
    }
    channel_update_state();
}

void channel_turn_off_all(void)
{
    channel_data.state = 0;
    channel_update_state();
}
