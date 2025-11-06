#pragma once
#include <PWMServo.h>
#include "config/config.h"

#if defined (TARGET_STM32)
void servo_init ();
void writeServo (uint32_t channel, uint32_t pin, float angle);

#elif defined (TARGET_TEENSY4)
void servo_init ();
void writeServo (float pitch, float roll);
#endif