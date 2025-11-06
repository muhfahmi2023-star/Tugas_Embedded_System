#include <Arduino.h>
#include "module_servo.h"
#include "config/config.h"

#if USE_SERVO
    #if defined (TARGET_STM32)
    HardwareTimer *servotim = new HardwareTimer (TIM2);
    
    void servo_init(){
    servotim -> setPWM (2, SERVO_4_PIN , 50, 7.5);
    servotim -> setPWM (3, SERVO_5_PIN, 50, 7.5);
    servotim -> setPWM (4, SERVO_6_PIN, 50, 7.5);
    }

    void writeServo (uint32_t channel, uint32_t pin, float angle){
        float duty = 5.0 + (angle / 180.0) * 5.0;
        servotim -> setPWM (channel, pin, 50, duty);
    }


    #elif defined (TARGET_TEENSY4)
        PWMServo servoPitch;
        PWMServo servoRight;
        PWMServo servoLeft;
    
        void servo_init(){
            servoPitch.attach(SERVO_6_PIN);
            servoRight.attach(SERVO_5_PIN);
            servoLeft.attach(SERVO_4_PIN);

            servoPitch.write(90);
            servoRight.write(90);
            servoLeft.write(90);
        }

        void writeServo(float pitch, float roll){
            pitch = constrain(pitch, 0, 180);
            roll  = constrain(roll, 0, 180);

            servoPitch.write(pitch);
            servoRight.write(roll);
            servoLeft.write(180 - roll);
        }
    #endif
#endif
