/*
 * Copyright 2022 Robert Carey
 */

#include "bsp.h"
#include "channel.h"
#include "driver/gpio.h"
#include "esp_log.h"

static const char *TAG = "channel";

#define CHANNELS_PIN_SEL  ((1ULL << CHANNEL_1_EN) | (1ULL << CHANNEL_2_EN) |\
                           (1ULL << CHANNEL_3_EN) | (1ULL << CHANNEL_4_EN))

#define HIGH 1
#define LOW 0

void channel_init(void)
{
    gpio_config_t io_conf = {0};
    io_conf.intr_type = GPIO_INTR_DISABLE;
    io_conf.mode = GPIO_MODE_OUTPUT;
    io_conf.pin_bit_mask = CHANNELS_PIN_SEL;
    io_conf.pull_down_en = 1;
    io_conf.pull_up_en = 0;
    gpio_config(&io_conf);

    channel_turn_off_all();
}

static uint32_t get_gpio_num(enum channels channel)
{
    switch (channel)
    {
    case CH_1: return CHANNEL_1_EN;
    case CH_2: return CHANNEL_2_EN;
    case CH_3: return CHANNEL_3_EN;
    case CH_4: return CHANNEL_4_EN;
    default: return CHANNEL_1_EN;
    }

    // We shouldn't reach this point
    return CHANNEL_1_EN;
}

void channel_turn_on(enum channels channel)
{
    ESP_LOGI(TAG, "Turn on channel %d\n", channel);
    gpio_set_level(get_gpio_num(channel), HIGH);
}

void channel_turn_off(enum channels channel)
{
    ESP_LOGI(TAG, "Turn off channel %d\n", channel);
    gpio_set_level(get_gpio_num(channel), LOW);
}

void channel_turn_on_all(void)
{
    for (int i = 0; i < CH_NUM; i++)
    {
        channel_turn_on(i);
    }
}

void channel_turn_off_all(void)
{
    for (int i = 0; i < CH_NUM; i++)
    {
        channel_turn_off(i);
    }
}
