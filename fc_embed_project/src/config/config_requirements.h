#pragma once
#include <stdint.h>
#include <Arduino.h>

//#define FC_board_A  //stm32+imu+servo
#define FC_board_B    //teensy4.0+imu+baro+servo

#if defined (FC_board_A)
    #define TARGET_STM32
    #define USE_IMU     1
    #define USE_BARO    0
    #define USE_SERVO   1
    #define USE_UART_1  1
    #define USE_RC_IN   1
    #define SERIAL_BAUD 57600

#elif defined (FC_board_B)
    #define TARGET_TEENSY4
    #define USE_IMU     1
    #define USE_BARO    1
    #define USE_SERVO   1
    #define USE_UART_1  1
    #define USE_RC_IN   1
    #define SERIAL_BAUD 57600

#else
#endif


