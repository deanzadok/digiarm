// motors_controller.cpp (Source file)
#include "motors_controller.h"

MotorsController::MotorsController(EncodersManager* encoders_mgr, MotorsDriver* motors_drv) {

  encoders_manager = encoders_mgr;
  motors_driver = motors_drv;
  Serial.println("MotorController created.");

  for (int i = 0; i < NUM_ENCODERS; i++) {

    // reset encoder positions
    encoders_norm_positions[i] = 0;

    // Initialize flags to mark if a motor can move CW or CCW
    motors_cw_flag[i] = true;
    motors_ccw_flag[i] = true;

    // Initializes encoder maximum position for CW and CCW motions
    encoders_cw_edges[i] = ENCODER_MAX_VAL;
    encoders_ccw_edges[i] = -ENCODER_MAX_VAL;
  }
}

// -----------------------------------------------------------
// ------------------ Calibration Functions ------------------
// -----------------------------------------------------------

// Rotate the motors CW and CCW to detect end of motion on each side for each motor
void MotorsController::calibrateMotors() {

  // reinitialize cw and ccw flags to mark if a motor can move CW or CCW
  // Crucial for the success of the calibration in case executed during work
  for (int i = 0; i < NUM_ENCODERS; i++) {
    motors_cw_flag[i] = true;
    motors_ccw_flag[i] = true;
  }


  // ------------ Fingers Calibration ------------
  // Calibrate motors 1 to 4
  const uint8_t motor_indices[] = {0, 1, 2, 3};
  const uint8_t pwm_values[] = {CALIBRATION_PWM, CALIBRATION_PWM, CALIBRATION_PWM, CALIBRATION_PWM};
  uint8_t num_motors_to_run = 4;

  // uint8_t num_motors_to_run = 3;
  // const uint8_t motor_indices[] = {0, 1, 3};
  // const uint8_t pwm_values[] = {CALIBRATION_PWM, CALIBRATION_PWM, CALIBRATION_PWM};

  // Rotate motors to find edges of fingers when flexing
  long* ccw_readings = calibrateMotorsCCW(motor_indices, pwm_values, num_motors_to_run);
  for (int i = 0; i < num_motors_to_run; i++) {
    encoders_ccw_edges[motor_indices[i]] = ccw_readings[i];
  }
  delay(1000); // wait one second before turning the other direction

  // Rotate  motors to find edges of fingers when extending
  long* cw_readings = calibrateMotorsCW(motor_indices, pwm_values, num_motors_to_run);
  for (int i = 0; i < num_motors_to_run; i++) {
    encoders_cw_edges[motor_indices[i]] = cw_readings[i];
  }
  delay(500); // wait half a second to continue

  // set normalized positions
  for (int i = 0; i < num_motors_to_run; i++) {
    
    // calculate max encoder range
    long encoder_motion_range = abs(encoders_cw_edges[motor_indices[i]] - encoders_ccw_edges[motor_indices[i]]);

    encoders_norm_positions[motor_indices[i]] = encoder_motion_range;
    encoders_ccw_edges[motor_indices[i]] = 0;
    encoders_cw_edges[motor_indices[i]] = encoder_motion_range;
  }

  Serial.println("Fingers Calibration: ");
  for (int i = 0; i < num_motors_to_run; i++) {
    Serial.print("Motor ");
    Serial.print(motor_indices[i]);
    Serial.print(" - CW: ");
    Serial.print(encoders_cw_edges[motor_indices[i]]);
    Serial.print(" CCW: ");
    Serial.println(encoders_ccw_edges[motor_indices[i]]);
  }
  
  // ------------ Thumb Calibration ------------
  const uint8_t thumb_motor_index[] = {4};
  const uint8_t thumb_pwm_value[] = {CALIBRATION_PWM};
  num_motors_to_run = 1;

  // Rotate motors to find edges of fingers when flexing
  long* thumb_ccw_readings = calibrateMotorsCCW(thumb_motor_index, thumb_pwm_value, num_motors_to_run);
  for (int i = 0; i < num_motors_to_run; i++) {
    encoders_ccw_edges[thumb_motor_index[i]] = thumb_ccw_readings[i];
  }
  delay(1000); // wait one second before turning the other direction

  // Rotate  motors to find edges of fingers when extending
  long* thumb_cw_readings = calibrateMotorsCW(thumb_motor_index, thumb_pwm_value, num_motors_to_run);
  for (int i = 0; i < num_motors_to_run; i++) {
    encoders_cw_edges[thumb_motor_index[i]] = thumb_cw_readings[i];
  }
  delay(500); // wait half a second to continue

  // set normalized positions - calculate max encoder range
  long thumb_motion_range = abs(encoders_cw_edges[thumb_motor_index[0]] - encoders_ccw_edges[thumb_motor_index[0]]);
  encoders_norm_positions[thumb_motor_index[0]] = thumb_motion_range;
  encoders_ccw_edges[thumb_motor_index[0]] = 0;
  encoders_cw_edges[thumb_motor_index[0]] = thumb_motion_range;

  Serial.println("Thumb Calibration: ");
  Serial.print("Motor ");
  Serial.print(thumb_motor_index[0]);
  Serial.print(" - CW: ");
  Serial.print(encoders_cw_edges[thumb_motor_index[0]]);
  Serial.print(" CCW: ");
  Serial.println(encoders_ccw_edges[thumb_motor_index[0]]);
  
  // ------------ Wrist Yaw Calibration ------------
  const uint8_t wrist_yaw_motor_index[] = {5};
  const uint8_t wrist_yaw_pwm_value[] = {CALIBRATION_PWM};
  num_motors_to_run = 1;

  // Rotate motors to find edges of fingers when flexing
  long* wrist_yaw_ccw_readings = calibrateMotorsCCW(wrist_yaw_motor_index, wrist_yaw_pwm_value, num_motors_to_run);
  for (int i = 0; i < num_motors_to_run; i++) {
    encoders_ccw_edges[wrist_yaw_motor_index[i]] = wrist_yaw_ccw_readings[i];
  }
  delay(1000); // wait one second before turning the other direction

  // Rotate  motors to find edges of fingers when extending
  long* wrist_yaw_cw_readings = calibrateMotorsCW(wrist_yaw_motor_index, wrist_yaw_pwm_value, num_motors_to_run);
  for (int i = 0; i < num_motors_to_run; i++) {
    encoders_cw_edges[wrist_yaw_motor_index[i]] = wrist_yaw_cw_readings[i];
  }
  delay(1000); // wait half a second to continue

  // set normalized positions - calculate max encoder range
  long wrist_yaw_motion_range = abs(encoders_cw_edges[wrist_yaw_motor_index[0]] - encoders_ccw_edges[wrist_yaw_motor_index[0]]);
  encoders_norm_positions[wrist_yaw_motor_index[0]] = wrist_yaw_motion_range;
  encoders_ccw_edges[wrist_yaw_motor_index[0]] = 0;
  encoders_cw_edges[wrist_yaw_motor_index[0]] = wrist_yaw_motion_range;

  // move motor back to original place
  rotateMotorCCW(wrist_yaw_motor_index[0], wrist_yaw_pwm_value[0], wrist_yaw_motion_range / 2);
  delay(500); // wait half a second to continue

  Serial.println("Wrist Yaw Calibration: ");
  Serial.print("Motor ");
  Serial.print(wrist_yaw_motor_index[0]);
  Serial.print(" - CW: ");
  Serial.print(encoders_cw_edges[wrist_yaw_motor_index[0]]);
  Serial.print(" CCW: ");
  Serial.println(encoders_ccw_edges[wrist_yaw_motor_index[0]]);
  
  // ------------ Wrist Roll Calibration ------------
  const uint8_t wrist_roll_motor_index[] = {6};
  const uint8_t wrist_roll_pwm_value[] = {170};
  num_motors_to_run = 1;

  // Rotate motors to find edges of fingers when flexing
  long* wrist_roll_ccw_readings = calibrateMotorsCCW(wrist_roll_motor_index, wrist_roll_pwm_value, num_motors_to_run);
  for (int i = 0; i < num_motors_to_run; i++) {
    encoders_ccw_edges[wrist_roll_motor_index[i]] = wrist_roll_ccw_readings[i];
  }
  delay(1000); // wait one second before turning the other direction

  // Rotate  motors to find edges of fingers when extending
  long* wrist_roll_cw_readings = calibrateMotorsCW(wrist_roll_motor_index, wrist_roll_pwm_value, num_motors_to_run);
  for (int i = 0; i < num_motors_to_run; i++) {
    encoders_cw_edges[wrist_roll_motor_index[i]] = wrist_roll_cw_readings[i];
  }
  delay(1000); // wait half a second to continue

  // set normalized positions - calculate max encoder range
  long wrist_roll_motion_range = abs(encoders_cw_edges[wrist_roll_motor_index[0]] - encoders_ccw_edges[wrist_roll_motor_index[0]]);
  encoders_norm_positions[wrist_roll_motor_index[0]] = wrist_roll_motion_range;
  encoders_ccw_edges[wrist_roll_motor_index[0]] = 0;
  encoders_cw_edges[wrist_roll_motor_index[0]] = wrist_roll_motion_range;

  // move motor back to original place
  rotateMotorCCW(wrist_roll_motor_index[0], wrist_roll_pwm_value[0], (wrist_roll_motion_range / 2) + (wrist_roll_motion_range / 4));
  delay(500); // wait half a second to continue

  Serial.println("Wrist Roll Calibration: ");
  Serial.print("Motor ");
  Serial.print(wrist_roll_motor_index[0]);
  Serial.print(" - CW: ");
  Serial.print(encoders_cw_edges[wrist_roll_motor_index[0]]);
  Serial.print(" CCW: ");
  Serial.println(encoders_ccw_edges[wrist_roll_motor_index[0]]);
  
}

// A function that handles multiple CW motions with edge limits
long* MotorsController::calibrateMotorsCW(const uint8_t* motor_indices, const uint8_t* pwm_values, uint8_t count) {
  
  // Create an array on the heap to store the final encoder readings
  // The caller is responsible for freeing this memory with 'delete[]'
  long* final_positions = new long[count];
  
  // Local arrays to manage the state of each motor during this function call
  // long encoder_reading_start[count];
  bool motor_still_moving[count];
  bool any_motor_is_moving = false;

  // --- Initialization Phase: Start all motors that can move ---
  for (uint8_t i = 0; i < count; ++i) {
    uint8_t motor_idx = motor_indices[i];
    long current_encoder_reading = encoders_manager->readEncoder(motor_idx);

    // Check if the motor is allowed to move and if it's already at the edge
    if (motors_cw_flag[motor_idx] && (current_encoder_reading < encoders_cw_edges[motor_idx])) {
      
      // Save starting state
      // encoder_reading_start[i] = current_encoder_reading;

      // Start the motor
      motors_driver->rotateMotorCW(motor_idx, pwm_values[i]);
      if (!motors_ccw_flag[motor_idx]) {
        encoders_manager->resetBuffer();
      }
      motors_ccw_flag[motor_idx] = true; // allow opposite direction
      
      motor_still_moving[i] = true;
      any_motor_is_moving = true;
      
    } else {
      // This motor cannot move, so we mark it as finished
      motor_still_moving[i] = false;
      final_positions[i] = current_encoder_reading; // Store the initial reading
    }
  }
  
  // --- Blocking Motion Phase: The main loop ---
  while (any_motor_is_moving) {
    any_motor_is_moving = false; // Reset the flag at the start of each loop iteration

    // Iterate through all motors to check their status
    for (uint8_t i = 0; i < count; ++i) {
      // Only process motors that are still marked as moving
      if (motor_still_moving[i]) {
        uint8_t motor_idx = motor_indices[i];
        long encoder_reading_current = encoders_manager->readEncoder(motor_idx);
        
        // Check for completion or stuck condition
        if (!motors_cw_flag[motor_idx] ||
            encoder_reading_current >= encoders_cw_edges[motor_idx] ||
            encoders_manager->isMotorStuck(motor_idx)) {
          
          // Motion is complete for this motor, stop it
          motors_driver->stopMotor(motor_idx);
          motor_still_moving[i] = false; // Mark it as no longer moving
          final_positions[i] = encoder_reading_current; // Store the final reading
          
          // If the reason was getting stuck or reaching edge of motion, update the global flag
          if (encoders_manager->isMotorStuck(motor_idx) || encoder_reading_current >= encoders_cw_edges[motor_idx]) {
            motors_cw_flag[motor_idx] = false;
          }
        } else {
          // This motor is still moving, so the main while loop should continue
          any_motor_is_moving = true;
        }
      }
    }
    
    // Add a small delay to avoid consuming all CPU cycles
    delay(ENCODER_DELAY);
  }
  
  // reset buffer after calibration
  encoders_manager->resetBuffer();

  // The function exits once all motors have completed their motion, and returns the array pointer
  return final_positions;
}

// The converted function that handles multiple CCW motions with edge limits
long* MotorsController::calibrateMotorsCCW(const uint8_t* motor_indices, const uint8_t* pwm_values, uint8_t count) {
  
  // Create an array on the heap to store the final encoder readings
  // The caller is responsible for freeing this memory with 'delete[]'
  long* final_positions = new long[count];
  
  // Local arrays to manage the state of each motor during this function call
  // long encoder_reading_start[count];
  bool motor_still_moving[count];
  bool any_motor_is_moving = false;

  // --- Initialization Phase: Start all motors that can move ---
  for (uint8_t i = 0; i < count; ++i) {
    uint8_t motor_idx = motor_indices[i];
    long current_encoder_reading = encoders_manager->readEncoder(motor_idx);

    // Check if the motor is allowed to move and if it's already at the edge
    if (motors_ccw_flag[motor_idx] && (current_encoder_reading > encoders_ccw_edges[motor_idx])) {
      
      // Save starting state
      // encoder_reading_start[i] = current_encoder_reading;

      // Start the motor
      motors_driver->rotateMotorCCW(motor_idx, pwm_values[i]);
      if (!motors_cw_flag[motor_idx]) {
        encoders_manager->resetBuffer();
      }
      motors_cw_flag[motor_idx] = true; // allow opposite direction
      
      motor_still_moving[i] = true;
      any_motor_is_moving = true;
      
    } else {
      // This motor cannot move, so we mark it as finished
      motor_still_moving[i] = false;
      final_positions[i] = current_encoder_reading; // Store the initial reading
    }
  }
  
  // --- Blocking Motion Phase: The main loop ---
  while (any_motor_is_moving) {
    any_motor_is_moving = false; // Reset the flag at the start of each loop iteration

    // Iterate through all motors to check their status
    for (uint8_t i = 0; i < count; ++i) {
      // Only process motors that are still marked as moving
      if (motor_still_moving[i]) {
        uint8_t motor_idx = motor_indices[i];
        long encoder_reading_current = encoders_manager->readEncoder(motor_idx);
        
        // Check for completion or stuck condition
        if (!motors_ccw_flag[motor_idx] ||
            encoder_reading_current <= encoders_ccw_edges[motor_idx] ||
            encoders_manager->isMotorStuck(motor_idx)) {
          
          // Motion is complete for this motor, stop it
          motors_driver->stopMotor(motor_idx);
          motor_still_moving[i] = false; // Mark it as no longer moving
          final_positions[i] = encoder_reading_current; // Store the final reading
          
          // If the reason was getting stuck, update the global flag
          if (encoders_manager->isMotorStuck(motor_idx) || encoder_reading_current <= encoders_ccw_edges[motor_idx]) {
            motors_ccw_flag[motor_idx] = false;
          }
        } else {
          // This motor is still moving, so the main while loop should continue
          any_motor_is_moving = true;
        }
      }
    }
    
    // Add a small delay to avoid consuming all CPU cycles
    delay(ENCODER_DELAY);
  }
  
  // reset buffer after calibration
  encoders_manager->resetBuffer();

  // The function exits once all motors have completed their motion, and returns the array pointer
  return final_positions;
}

// -----------------------------------------------------------
// ---------------- Motion Control Functions -----------------
// -----------------------------------------------------------

// complete a CW motion of motor #motor_idx with a PWM value of pwm_value and for encoder_delta steps
long MotorsController::rotateMotorCW(uint8_t motor_idx, uint8_t pwm_value, uint16_t encoder_delta) {

  // save encoder reading before the motion starts 
  long encoder_position_start = encoders_norm_positions[motor_idx];
  long encoder_reading_start = encoders_manager->readEncoder(motor_idx);
  long encoder_reading_current = encoder_reading_start;

  // do not obey if motor reached the edge of motion
  if (!motors_cw_flag[motor_idx]) {
    return encoder_position_start;
  }

  // start the motor and make sure that the opposite direction is now available
  motors_driver->rotateMotorCW(motor_idx, pwm_value);
  if (!motors_ccw_flag[motor_idx]) { // make sure to reset the buffer if the motor got stuck in the opposite direction
    encoders_manager->resetBuffer();
  }
  motors_ccw_flag[motor_idx] = true;

  while (motors_cw_flag[motor_idx] && 
         abs(encoder_reading_current - encoder_reading_start) < encoder_delta &&
         encoders_norm_positions[motor_idx] < encoders_cw_edges[motor_idx])  {
    
    // read encoder value during motor motion and update encoder position
    encoder_reading_current = encoders_manager->readEncoder(motor_idx);
    encoders_norm_positions[motor_idx] = encoder_position_start + abs(encoder_reading_current - encoder_reading_start);

    // check if motor got stuck or reached end delta and stop the motor - do not wait for the next iteration to save time
    if (abs(encoder_reading_current - encoder_reading_start) >= encoder_delta) {
      motors_driver->stopMotor(motor_idx);
    }
    if (encoders_manager->isMotorStuck(motor_idx)) {
      motors_driver->stopMotor(motor_idx);
      motors_cw_flag[motor_idx] = false;
    }
    delay(ENCODER_DELAY);
  }
  // if the motion is completed, stop the motor without changing the flag of motion
  motors_driver->stopMotor(motor_idx);

  Serial.print("Motor ");
  Serial.print(motor_idx);
  Serial.print(" motion ended. Position: ");
  Serial.println(encoders_norm_positions[motor_idx]);

  // return updated encoder position
  return encoders_norm_positions[motor_idx];
}

// complete a CCW motion of motor #motor_idx with a PWM value of pwm_value and for encoder_delta steps
long MotorsController::rotateMotorCCW(uint8_t motor_idx, uint8_t pwm_value, uint16_t encoder_delta) {

  // save encoder reading before the motion starts
  long encoder_position_start = encoders_norm_positions[motor_idx];
  long encoder_reading_start = encoders_manager->readEncoder(motor_idx);
  long encoder_reading_current = encoder_reading_start;

  // do not obey if motor reached the edge of motion
  if (!motors_ccw_flag[motor_idx]) {
    return encoder_position_start;
  }

  // start the motor and make sure that the opposite direction is now available
  motors_driver->rotateMotorCCW(motor_idx, pwm_value);
  if (!motors_cw_flag[motor_idx]) { // make sure to reset the buffer if the motor got stuck in the opposite direction
    encoders_manager->resetBuffer();
  }
  motors_cw_flag[motor_idx] = true;

  while (motors_ccw_flag[motor_idx] &&
         abs(encoder_reading_current - encoder_reading_start) < encoder_delta && 
         encoders_norm_positions[motor_idx] > encoders_ccw_edges[motor_idx]) {
    
    // read encoder value during motor motion and update encoder position
    encoder_reading_current = encoders_manager->readEncoder(motor_idx);
    encoders_norm_positions[motor_idx] = encoder_position_start - abs(encoder_reading_current - encoder_reading_start);

    // check if motor got stuck or reached end delta and stop the motor - do not wait for the next iteration to save time
    if (abs(encoder_reading_current - encoder_reading_start) >= encoder_delta) {
      motors_driver->stopMotor(motor_idx);
    }
    if (encoders_manager->isMotorStuck(motor_idx)) {
      motors_driver->stopMotor(motor_idx);
      motors_ccw_flag[motor_idx] = false;
    }
    delay(ENCODER_DELAY);
  }
  // if the motion is completed, stop the motor without changing the flag of motion
  motors_driver->stopMotor(motor_idx);

  Serial.print("Motor ");
  Serial.print(motor_idx);
  Serial.print(" motion ended. Position: ");
  Serial.println(encoders_norm_positions[motor_idx]);

  // return updated encoder position
  return encoders_norm_positions[motor_idx];
}

// complete CW or CCW motions for all motors simultaneously
void MotorsController::rotateMotorsSimultaneously(uint8_t* motor_indices, uint8_t* pwm_values, uint16_t* encoder_positions,  uint8_t motors_count) {

  long encoder_position_start[motors_count];
  long encoder_reading_start[motors_count];
  long encoder_deltas[motors_count];
  bool any_motor_is_moving = false;
  bool motor_still_moving[motors_count];

  // --- Initialization Phase: Start all motors that can move ---
  for (uint8_t i = 0; i < motors_count; ++i) {
    uint8_t motor_idx = motor_indices[i];

    // Save starting states
    encoder_reading_start[i] = encoders_manager->readEncoder(motor_idx);
    encoder_position_start[i] = encoders_norm_positions[motor_idx];

    // Compute required encoder delta to execute, based on sent encoder position
    long encoder_full_delta = encoders_cw_edges[motor_idx] - encoders_ccw_edges[motor_idx];
    long encoder_target_position = encoders_ccw_edges[motor_idx] + encoder_full_delta * (encoder_positions[i] / 255.0);
    // calculate encoder delta required to move
    // if ((is_cw_motion && encoder_target_position <= encoder_position_start[i]) ||
    //     (!is_cw_motion && encoder_target_position >= encoder_position_start[i])) {
    //   encoder_deltas[i] = 0;
    // } else {
    //   encoder_deltas[i] = abs(encoder_target_position - encoder_position_start[i]);
    // }

    // determine required direction
    encoder_deltas[i] = encoder_target_position - encoder_position_start[i];
    bool is_cw_motion = true;
    if (encoder_deltas[i] <=0) {
      is_cw_motion = false;
    }

    Serial.print("encoder_full_delta: ");
    Serial.println(encoder_full_delta);
    Serial.print("encoders_ccw_edge: ");
    Serial.println(encoders_ccw_edges[motor_idx]);
    Serial.print("encoder_target_position: ");
    Serial.println(encoder_target_position);
    Serial.print("encoder_position_start: ");
    Serial.println(encoder_position_start[i]);
    Serial.print("Computed encoder_deltas: ");
    Serial.println(encoder_deltas[i]);

    // Check if the motor is allowed to move in the requested direction
    // bool is_cw_motion = motor_dirs[i];
    if ((is_cw_motion && motors_cw_flag[motor_idx]) || (!is_cw_motion && motors_ccw_flag[motor_idx])) {

      // ABORT: if the motor was not calibrated properly
      if (abs(encoders_cw_edges[motor_idx]) == ENCODER_MAX_VAL) {
        return;
      }

      // Start the motor based on the direction - allowed CW motion
      if (encoder_deltas[i] > 0 && is_cw_motion && encoder_position_start[i] < encoders_cw_edges[i]) {
        motors_driver->rotateMotorCW(motor_idx, pwm_values[i]);
        if (!motors_ccw_flag[motor_idx]) {
          encoders_manager->resetBuffer();
        }
        motors_ccw_flag[motor_idx] = true; // allow opposite direction

        motor_still_moving[i] = true;
        any_motor_is_moving = true;
      } else if (encoder_deltas[i] < 0 && !is_cw_motion && encoder_position_start[i] > encoders_ccw_edges[i] ) { // allowed CCW motion
        motors_driver->rotateMotorCCW(motor_idx, pwm_values[i]);
        if (!motors_cw_flag[motor_idx]) {
          encoders_manager->resetBuffer();
        }
        motors_cw_flag[motor_idx] = true; // allow opposite direction

        motor_still_moving[i] = true;
        any_motor_is_moving = true;
      } else { // motion is not allowed for the requested direction
        motor_still_moving[i] = false;
      }
    } else {
      // This motor cannot move, so we mark it as finished
      motor_still_moving[i] = false;
    }
  }

  // --- Blocking Motion Phase: The main loop ---
  while (any_motor_is_moving) {
    any_motor_is_moving = false; // Reset the flag at the start of each loop iteration

    // Iterate through all motors to check their status
    for (uint8_t i = 0; i < motors_count; ++i) {
      // Only process motors that are still marked as moving
      if (motor_still_moving[i]) {
        uint8_t motor_idx = motor_indices[i];
        // bool is_cw_motion = motor_dirs[i];
        bool is_cw_motion = true;
        if (encoder_deltas[i] <=0) {
          is_cw_motion = false;
        }

        // read encoder and update normalized position
        long encoder_reading_current = encoders_manager->readEncoder(motor_idx);
        if (is_cw_motion) { // CW motion - increase position
          encoders_norm_positions[motor_idx] = encoder_position_start[i] + abs(encoder_reading_current - encoder_reading_start[i]);
        } else { // CCW motion - decrease position
          encoders_norm_positions[motor_idx] = encoder_position_start[i] - abs(encoder_reading_current - encoder_reading_start[i]);
        }

        // Determine if motion should be allowed depend on CW and CCW edges and motion flags
        bool motion_allowed = is_cw_motion ? motors_cw_flag[motor_idx] : motors_ccw_flag[motor_idx];
        if (is_cw_motion && encoders_norm_positions[motor_idx] >= encoders_cw_edges[motor_idx]) {
          motion_allowed = false;
          motors_cw_flag[motor_idx] = false;
        }
        if (!is_cw_motion && encoders_norm_positions[motor_idx] <= encoders_ccw_edges[motor_idx]) {
          motion_allowed = false;
          motors_ccw_flag[motor_idx] = false;
        }

        // Check for completion or stuck condition
        if (!motion_allowed ||
            abs(encoder_reading_current - encoder_reading_start[i]) >= abs(encoder_deltas[i]) ||
            encoders_manager->isMotorStuck(motor_idx)) {
          
          // Motion is complete for this motor, stop it
          motors_driver->stopMotor(motor_idx);
          motor_still_moving[i] = false; // Mark it as no longer moving
          
          // If the reason was getting stuck, update the global flag
          if (encoders_manager->isMotorStuck(motor_idx)) {
            if (is_cw_motion) {
              motors_cw_flag[motor_idx] = false;
            } else {
              motors_ccw_flag[motor_idx] = false;
            }
          }
        } else {
          // This motor is still moving, so the main while loop should continue
          any_motor_is_moving = true;
        }
      }
    }
    // Add a small delay to securely allow encoder movement between readings
    delay(ENCODER_DELAY);
  }
  // The function exits once all motors have completed their motion
}


