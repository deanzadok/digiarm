// motors_driver.cpp (Source file)
#include "motors_driver.h"

MotorsDriver::MotorsDriver() {

  // set PWN and direction pins
  for (int i = 0; i < num_motors; i++) {
    pinMode(pwm_pins[i], OUTPUT);
    pinMode(dir_pins[i], OUTPUT);
  }

  // enable motor control
  pinMode(motors_enable_pin, OUTPUT);
  digitalWrite(motors_enable_pin, LOW);
}

void MotorsDriver::rotateMotorCW(uint8_t motor_idx, uint8_t pwm_value) {

  digitalWrite(dir_pins[motor_idx], HIGH);
  analogWrite(pwm_pins[motor_idx], pwm_value);
}

void MotorsDriver::rotateMotorCCW(uint8_t motor_idx, uint8_t pwm_value) {

  digitalWrite(dir_pins[motor_idx], LOW);
  analogWrite(pwm_pins[motor_idx], pwm_value);
}

void MotorsDriver::stopMotor(uint8_t motor_idx) {

  analogWrite(pwm_pins[motor_idx], 0);
}
