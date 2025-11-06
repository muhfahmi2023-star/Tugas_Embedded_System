#pragma once
#include <Adafruit_MPU6050.h>
#include <SimpleKalmanFilter.h>

void IMU_init();
void IMU_update (float &pitch_out, float &roll_out);
