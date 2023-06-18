/*
 * Copyright 2022 Robert Carey
 */

#pragma once

#include "soc/touch_sensor_channel.h"

#define CHANNEL_1_EN    23
#define CHANNEL_2_EN    22
#define CHANNEL_3_EN    21
#define CHANNEL_4_EN    19

#define TOUCH_PAD_NUM 5
#define TOUCH_PAD_PWR TOUCH_PAD_GPIO4_CHANNEL
#define TOUCH_PAD_CH1 TOUCH_PAD_GPIO2_CHANNEL
#define TOUCH_PAD_CH2 TOUCH_PAD_GPIO27_CHANNEL
#define TOUCH_PAD_CH3 TOUCH_PAD_GPIO33_CHANNEL
#define TOUCH_PAD_CH4 TOUCH_PAD_GPIO32_CHANNEL
