/*
 * Copyright 2022 Robert Carey
 */

#include "stdio.h"
#include "esp_log.h"


#include "comms.h"
#include "channel.h"

static const char *TAG = "main";

void app_main(void)
{
    /* Put this at the start to turn all channels off as fast as possible.
       Will do this in hardware for the next revision. */
    channel_init();

    comms_init();
}
