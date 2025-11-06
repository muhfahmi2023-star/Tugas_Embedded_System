#include <Arduino.h>
#include "config/config.h"
#include "module_UART_1.h"
#include "config/config_requirements.h"

#if USE_UART_1
    void init_UART (){
        Serial.begin (SERIAL_BAUD);
        while (!Serial){
        }
    }

    void kirimdata (float altitude){
        Serial.print ("Ketinggian Wahana : ");
        Serial.print (altitude);
    }

#endif