#include <Arduino.h>
#include "config/config.h"
#include "module_ms5611.h"


#if USE_BARO
//MS5611 baro;

MS5611_SPI baro (SPI1_CS_PIN, SPI1_MOSI_PIN, SPI1_MISO_PIN, SPI1_SCK_PIN);

void BARO_init(){
    if (!baro.begin()){
        Serial.println("device tidak terdeteksi");
        while (1);
    }
}

float baca_Altitude(){
    baro.read();
    float pressure = baro.getPressure();
    //float suhu = baro.getTemperature();

    float altitude = 44330.0 * (1.0 - pow(pressure / 101325.0, 0.1903));
    return altitude;
}
#endif