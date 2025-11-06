#pragma once
#include <Arduino.h>
#include "config/config.h"

extern volatile uint16_t ch1_val, ch2_val, ch6_val;
void RC_init();
void RC_update();