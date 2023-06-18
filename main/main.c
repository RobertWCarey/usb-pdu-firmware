/*
 * Copyright 2022 Robert Carey
 */

#include "stdio.h"
#include "esp_log.h"


#include "comms.h"
#include "channel.h"
#include "touch_sensor.h"

void app_main(void)
{
    /* Put this at the start to turn all channels off as fast as possible.
       Will do this in hardware for the next revision. */
    channel_init();

    touch_sensor_init();
#ifdef CONFIG_COMMS_ENABLED
    comms_init();
#endif
}
