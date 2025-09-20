/*
 * Copyright 2022 Robert Carey
 */

#pragma once

/**
 * Function to initialise the communications subsystem. The Non-volatile storage (NVS) must be
 * initialised before calling this function.
 */
void comms_init(void);
