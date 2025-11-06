#include <Arduino.h>
#include "config/config.h"
#include "modules/IMU/module_mpu6050.h"
#include "modules/Servo/module_servo.h"
#include "modules/RC_IN/module_RC_IN.h"
#include "modules/UART_1/module_UART_1.h"
#include "modules/Baro/module_ms5611.h"


// put function declarations here:
//int myFunction(int, int);

//kontrol var
float s=0;
float t=0;
int gyro_pitch_input, gyro_roll_input;
int acc_pitch_input, acc_roll_input;
int pitch_output, roll_output;
int Kp = 4;
int Kd = 2;
int prev_errorp = 0;
int prev_errorr = 0;

void setup() {
  #if USE_IMU
  IMU_init();
  #endif

  #if USE_SERVO
  servo_init();
  #endif

  #if USE_RC_IN
  RC_init();
  #endif

  #if USE_UART_1
  init_UART();
  #endif

  #if USE_BARO
  BARO_init();
  #endif
}

void loop() {
  // put your main code here, to run repeatedly:

  #if defined (TARGET_STM32)
  RC_update();
  bool AUTO = (ch6_val > 1500);

  if (!AUTO){
    float servo_pitch_pos = map (ch2_val, 1000, 2000, 0, 180);
    float servo_roll_pos = map (ch1_val, 1000, 2000, 0, 180);

     writeServo (2, SERVO_4_PIN ,servo_roll_pos);
     writeServo (3, SERVO_5_PIN, servo_roll_pos);
     writeServo (4, SERVO_6_PIN, servo_pitch_pos);
    delay (10);
  }
  else{
    float pitch, roll;
    IMU_update (pitch, roll);

    gyro_pitch_input = pitch;
    gyro_roll_input  = roll;
    acc_pitch_input = pitch;
    acc_roll_input  = roll;

    // Calculate the error between the desired angle and the current angle
    int errorp = acc_pitch_input - gyro_pitch_input;
    int errorr = acc_roll_input - gyro_roll_input;

    // Calculate the derivative of the error
    int d_errorp = errorp - prev_errorp;
    int d_errorr = errorr - prev_errorr;

    // Store the current error as the previous error for the next iteration
    prev_errorp = errorp;
    prev_errorr = errorr;

    //pid sederhana
    pitch_output = Kp * errorp + Kd * d_errorp;
    roll_output = Kp * errorr + Kd * d_errorr;

    pitch_output = constrain (map(pitch_output,-90, 90, 0, 180), 0, 180);
    roll_output = constrain (map(roll_output,-90, 90, 0, 180), 0, 180);

    //writeServo(pitch_output, roll_output);
    writeServo (2, SERVO_4_PIN, 180 - roll_output);
    writeServo (3, SERVO_5_PIN, roll_output);
    writeServo (4, SERVO_6_PIN, pitch_output);

    delay(10);
  }

  #elif defined (TARGET_TEENSY4)

  float altitude_wahana = baca_Altitude();
  kirimdata (altitude_wahana);

  RC_update();
  bool AUTO = (ch6_val > 1500);

  if (!AUTO){
    float servo_pitch_pos = map (ch2_val, 1000, 2000, 0, 180);
    float servo_roll_pos = map (ch1_val, 1000, 2000, 0, 180);

    writeServo(servo_pitch_pos, servo_roll_pos);
    delay(10);
    return;
  }
  else{
    float pitch, roll;
    IMU_update (pitch, roll);

    gyro_pitch_input = pitch;
    gyro_roll_input  = roll;
    acc_pitch_input = pitch;
    acc_roll_input  = roll;

    // Calculate the error between the desired angle and the current angle
    int errorp = acc_pitch_input - gyro_pitch_input;
    int errorr = acc_roll_input - gyro_roll_input;

    // Calculate the derivative of the error
    int d_errorp = errorp - prev_errorp;
    int d_errorr = errorr - prev_errorr;

    // Store the current error as the previous error for the next iteration
    prev_errorp = errorp;
    prev_errorr = errorr;

    //pid sederhana
    pitch_output = Kp * errorp + Kd * d_errorp;
    roll_output = Kp * errorr + Kd * d_errorr;

    pitch_output = constrain (map(pitch_output,-90, 90, 0, 180), 0, 180);
    roll_output = constrain (map(roll_output,-90, 90, 0, 180), 0, 180);

    writeServo(pitch_output, roll_output);

    delay(10);

  }

  #endif
}

