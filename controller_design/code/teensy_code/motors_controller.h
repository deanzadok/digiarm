// motors_controller.h (Header file)
#ifndef MOTORS_CONTROLLER_H
#define MOTORS_CONTROLLER_H

#define ENCODER_DELAY 50
#define ENCODER_MAX_VAL 9999999
#define CALIBRATION_PWM 100

#include "motors_driver.h"
#include "encoders_manager.h"

class MotorsController {
private:
  EncodersManager* encoders_manager; // Pointer to the EncodersManager instance
  MotorsDriver* motors_driver;       // Pointer to the MotorsDriver instance

  // storage of encoders positions and edges
  long encoders_norm_positions[NUM_ENCODERS];
  long encoders_cw_edges[NUM_ENCODERS];
  long encoders_ccw_edges[NUM_ENCODERS];

  bool is_encoder_ccw_edges[NUM_ENCODERS];


  // flags to mark if a motor can move CW or CCW
  bool motors_cw_flag[NUM_ENCODERS];
  bool motors_ccw_flag[NUM_ENCODERS];

public:

  MotorsController(EncodersManager* encoders_mgr, MotorsDriver* motors_drv); // Constructor declaration

  // calibration functions
  void calibrateMotors();
  long* calibrateMotorsCW(const uint8_t* motor_indices, const uint8_t* pwm_values, uint8_t count);
  long* calibrateMotorsCCW(const uint8_t* motor_indices, const uint8_t* pwm_values, uint8_t count);

  // motor motion control functions
  long rotateMotorCW(uint8_t motor_idx, uint8_t pwm_value, uint16_t encoder_delta);
  long rotateMotorCCW(uint8_t motor_idx, uint8_t pwm_value, uint16_t encoder_delta);
  void rotateMotorsSimultaneously(uint8_t* motor_indices, uint8_t* pwm_values, uint16_t* encoder_deltas, uint8_t motors_count);
  // uint8_t* motor_dirs, 
};

#endif // MOTORS_CONTROLLER_H