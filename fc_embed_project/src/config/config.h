#pragma once
#include "config_requirements.h"


//Pin mapping
#if defined (TARGET_STM32)

    #define IMU_SDA_PIN         PB7    
    #define IMU_SCL_PIN         PB6
    #define IMU_INT_PIN         PB8

    #define SERIAL_RX1_PIN      PA10
    #define SERIAL_TX1_PIN      PA9

    #define SPI1_CS_PIN         PA4
    #define SPI1_MOSI_PIN       PA7
    #define SPI1_MISO_PIN       PA6
    #define SPI1_SCK_PIN        PA5

    #define SERVO_1_PIN         PE9
    #define SERVO_2_PIN         PE11
    #define SERVO_3_PIN         PE13
    #define SERVO_4_PIN         PA1
    #define SERVO_5_PIN         PA2
    #define SERVO_6_PIN         PA3


#elif defined (TARGET_TEENSY4)

    #define IMU_SDA_PIN         18
    #define IMU_SCL_PIN         19
    #define IMU_INT_PIN         17

    #define SERIAL_RX1_PIN      0
    #define SERIAL_TX1_PIN      1

    #define SPI1_CS_PIN         10
    #define SPI1_MOSI_PIN       11
    #define SPI1_MISO_PIN       12
    #define SPI1_SCK_PIN        13

    #define SERVO_1_PIN         2 //ROLL
    #define SERVO_2_PIN         3 //PITCH
    #define SERVO_3_PIN         4 //MODE
    #define SERVO_4_PIN         5 //S_left
    #define SERVO_5_PIN         6 //S_right
    #define SERVO_6_PIN         7 //S_pitch


#endif