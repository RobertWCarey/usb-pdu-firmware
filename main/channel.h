/*
 * Copyright 2022 Robert Carey
 */

#pragma once

enum channels
{
    CH_1,
    CH_2,
    CH_3,
    CH_4,
    CH_NUM
};

/**
 * Initialises the channel module. All channels default to the value stored in the Non-volatile
 * storage (NVS). If there is no value stored in the NVS, the default will be off.
 *
 * @note  Function to initialise the communications subsystem. The Non-volatile storage (NVS) must
 * be initialised before calling this function.
 */
void channel_init(void);

/* Note this API is not thread safe. */
void channel_turn_on(enum channels channel);
void channel_turn_off(enum channels channel);
void channel_turn_on_all(void);
void channel_turn_off_all(void);
