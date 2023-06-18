#include "touch_sensor.h"


#include <stdio.h>
#include <inttypes.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/touch_pad.h"
#include "esp_log.h"

#include "bsp.h"
#include "channel.h"

static const char *TAG = "Touch sensor";

#define TOUCH_THRESH_NO_USE   (0)
#define TOUCH_THRESH_PERCENT  (80)
#define TOUCHPAD_FILTER_TOUCH_PERIOD (20)

struct touch_pad_info
{
    touch_pad_t touch_pad;
    uint32_t init_val;
    enum channels channel;
    bool activated;
};

static struct touch_pad_info pads[TOUCH_PAD_NUM] =
{
    {
        .touch_pad = TOUCH_PAD_PWR,
        .init_val = 250,
        .channel = CH_NUM
    },
    {
        .touch_pad = TOUCH_PAD_CH1,
        .init_val = 320,
        .channel = CH_1
    },
    {
        .touch_pad = TOUCH_PAD_CH2,
        .init_val = 470,
        .channel = CH_2
    },
    {
        .touch_pad = TOUCH_PAD_CH3,
        .init_val = 510,
        .channel = CH_3
    },
    {
        .touch_pad = TOUCH_PAD_CH4,
        .init_val = 440,
        .channel = CH_4
    },
};

static void touch_sensor_set_channel(struct touch_pad_info *pad)
{
    if (pad->channel >= CH_NUM)
    {
        if (pad->activated)
        {
            channel_turn_off_all();
            pad->activated = false;
        }
        else
        {
            channel_turn_on_all();
            pad->activated = true;
        }
    }
    else
    {
        if (pad->activated)
        {
            channel_turn_off(pad->channel);
            pad->activated = false;
        }
        else
        {
            channel_turn_on(pad->channel);
            pad->activated = true;
        }
    }
}

/*
  Check if any of touch pads has been activated
  by reading a table updated by rtc_intr()
  If so, then print it out on a serial monitor.
  Clear related entry in the table afterwards

  In interrupt mode, the table is updated in touch ISR.

  In filter mode, we will compare the current filtered value with the initial one.
  If the current filtered value is less than 80% of the initial value, we can
  regard it as a 'touched' event.
  When calling touch_pad_init, a timer will be started to run the filter.
  This mode is designed for the situation that the pad is covered
  by a 2-or-3-mm-thick medium, usually glass or plastic.
  The difference caused by a 'touch' action could be very small, but we can still use
  filter mode to detect a 'touch' event.
 */
static void touch_sensor_read_task(void *pvParameter)
{
    while (1)
    {
        //filter mode, disable touch interrupt
        touch_pad_intr_disable();
        touch_pad_clear_status();
        for (int i = 0; i < TOUCH_PAD_NUM; i++)
        {
            uint16_t value = 0;
            touch_pad_read_filtered(pads[i].touch_pad, &value);
            if (value < pads[i].init_val * TOUCH_THRESH_PERCENT / 100)
            {
                ESP_LOGI(TAG, "T%d activated!", pads[i].touch_pad);
                ESP_LOGI(TAG, "value: %"PRIu16"; init val: %"PRIu32, value, pads[i].init_val);
                touch_sensor_set_channel(&pads[i]);
                vTaskDelay(200 / portTICK_PERIOD_MS);
            }
        }

        vTaskDelay(20 / portTICK_PERIOD_MS);
    }
}

/*
 * Before reading touch pad, we need to initialize the RTC IO.
 */
static void touch_sensor_config_io(void)
{
    for (int i = 0; i < TOUCH_PAD_NUM; i++)
    {
        touch_pad_config(pads[i].touch_pad, TOUCH_THRESH_NO_USE);
    }
}

void touch_sensor_init(void)
{
    // Initialize touch pad peripheral, it will start a timer to run a filter
    ESP_LOGI(TAG, "Initializing touch sensors");
    ESP_ERROR_CHECK(touch_pad_init());
    // Set reference voltage for charging/discharging
    // For most usage scenarios, we recommend using the following combination:
    // the high reference valtage will be 2.7V - 1V = 1.7V, The low reference voltage will be 0.5V.
    touch_pad_set_voltage(TOUCH_HVOLT_2V7, TOUCH_LVOLT_0V5, TOUCH_HVOLT_ATTEN_1V);
    // Init touch pad IO
    touch_sensor_config_io();
    // Initialize and start a software filter to detect slight change of capacitance.
    touch_pad_filter_start(TOUCHPAD_FILTER_TOUCH_PERIOD);
    // Start a task to show what pads have been touched
    xTaskCreate(&touch_sensor_read_task, "touch_sensor_read_task", 4096, NULL, 5, NULL);
}
