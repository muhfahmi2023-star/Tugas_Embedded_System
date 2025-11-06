#include <Arduino.h>
#include "module_mpu6050.h"
#include "config/config.h"
#include <Wire.h>


#if USE_IMU
Adafruit_MPU6050 mpu;
SimpleKalmanFilter xKalmanFilter(0.1, 0.01, 0.02); //pitch
SimpleKalmanFilter yKalmanFilter(0.1, 0.01, 0.02); //roll
SimpleKalmanFilter zKalmanFilter(0.1, 0.01, 0.02); //roll

void IMU_init(){
    Wire.setSDA(IMU_SDA_PIN);
    Wire.setSCL(IMU_SCL_PIN);
    Wire.begin();

    if (!mpu.begin(0x68, &Wire)) {
        Serial.println("MPU6050 not found!");
        while (1) delay(10);
    }
    mpu.setAccelerometerRange(MPU6050_RANGE_4_G);
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
}

void IMU_update (float &pitch_out, float &roll_out){
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    float estX = xKalmanFilter.updateEstimate(a.acceleration.x);
    float estY = yKalmanFilter.updateEstimate(a.acceleration.y);
    float estZ = a.acceleration.z;

    //sudut
    float gyro_pitch_in = g.gyro.y / 131.0;
    float gyro_roll_in = g.gyro.x / 131.0;

    float acc_pitch = atan2 (estY, estZ) * 180 / PI;
    float acc_roll = atan2 (estX, estZ) * 180 / PI;

    pitch_out = 0.98 * (pitch_out + gyro_pitch_in * 0.01 ) + 0.02 * acc_pitch;
    roll_out = 0.98 * (roll_out + gyro_roll_in * 0.01 ) + 0.02 * acc_roll;
}

#endif