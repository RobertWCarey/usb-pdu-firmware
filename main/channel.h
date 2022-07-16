/*
 * Copyright 2022 Robert Carey
 */

#pragma once

enum channels{
    CH_1,
    CH_2,
    CH_3,
    CH_4,
    CH_NUM
};

/**
 * Initialises the channel module. All channels default to off.
 *
 */
void channel_init(void);
void channel_turn_on(enum channels channel);
void channel_turn_off(enum channels channel);
void channel_turn_on_all(void);
void channel_turn_off_all(void);
