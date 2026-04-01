// motors_driver.h (Header file)
#ifndef MOTORS_DRIVER_H
#define MOTORS_DRIVER_H

#include <Arduino.h>


const uint8_t motors_enable_pin = 28;

// old circuit pins:
// const uint8_t num_motors = 9;
// const uint8_t pwm_pins[] = {2, 3, 4, 5, 6, 7, 8, 9, 10};
// const uint8_t dir_pins[] = {23, 22, 21, 20, 19, 18, 17, 16, 15};
// new circuit pins:
const uint8_t num_motors = 7;
const uint8_t pwm_pins[] = {2, 3, 4, 5, 6, 7, 8};
const uint8_t dir_pins[] = {23, 22, 21, 20, 19, 18, 17};

class MotorsDriver {
public:

  MotorsDriver(); // Constructor declaration

  // motor management functions
  void rotateMotorCW(uint8_t motor_idx, uint8_t pwm_value);
  void rotateMotorCCW(uint8_t motor_idx, uint8_t pwm_value);
  void stopMotor(uint8_t motor_idx);
};

#endif // MOTORS_DRIVER_H