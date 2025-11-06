#include <Arduino.h>
#include "config/config.h"
#include "config/config_requirements.h"

#if USE_UART_1
void  init_UART ();

void kirimdata (float altitude);

#endif