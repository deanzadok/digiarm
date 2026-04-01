#define RED_LED 29 // macro for red led color
#define GREEN_LED 30 // macro for green led color
#define BLUE_LED 31 // macro for blue led color

#define BUTTON_PIN1 14 // macro for button #1
#define BUTTON_PIN2 41 // macro for button #1

#define SERIAL_RX_PIN 0 // Rx pin
#define SERIAL_TX_PIN 1 // Tx pin

#define NUM_MOTORS 8 // Tx pin

// #define PWM_VAL 180 // pwm value for pressing on a button
// #define THUMB_PWM_VAL 120 // pwm value for using the motor of the thumb

#include "motors_controller.h"

// Structure to receive data
// MUST match the sender's structure
typedef struct struct_message {
  uint8_t motor_mask;
  // uint8_t motor_dirs;
  uint8_t motor_pwms[NUM_MOTORS]; // each is a number from 0 to 255 representing 0 for the lowest speed and 255 for the highest speed
  uint16_t encoder_positions[NUM_MOTORS]; // each is a number from 0 to 255 representing 0 for the lowest CCW motion and 255 for the highest CW most
} struct_message;
struct_message message_holder;

EncodersManager encoders_manager; // manager to inspect encoders positions
MotorsDriver motors_driver;       // manager to start motors motion
MotorsController motors_controller(&encoders_manager, &motors_driver); // main controller for all motors

// functions declaration
// void moveSingleMotor();
void setLedPins(uint8_t red_state, uint8_t green_state, uint8_t blue_state);
void turnOffLeds();
void processMotorInstruction(const struct_message& message);

void setup() {
  // Start Serial for debugging
  Serial.begin(115200);
  Serial1.begin(115200); // Use Serial1 (pins 1, 2)

  // set led pins
  pinMode(RED_LED, OUTPUT); // red
  pinMode(GREEN_LED, OUTPUT); // green
  pinMode(BLUE_LED, OUTPUT); // blue
  
  // set button events
  pinMode(BUTTON_PIN1, INPUT_PULLUP); // Use INPUT_PULLUP for a button connected to ground
  pinMode(BUTTON_PIN2, INPUT_PULLUP); // Use INPUT_PULLUP for a button connected to ground

  // motors_driver.rotateMotorCW(2, 120);
  // delay(800);
  // motors_driver.stopMotor(2);
  // delay(500);

  // motors_controller.rotateMotorCCW(2, 120, 200);

  // setLedPins(0,1,0);
}

void loop() {

  // Use a constant for the size to avoid the signed/unsigned warning
  const size_t message_size = sizeof(struct_message);

  if (digitalRead(BUTTON_PIN1) == LOW) { // Button is pressed (HIGH when using pull-down)

    // calibrate motors
    motors_controller.calibrateMotors();
    // motors_controller.rotateMotorCCW(6, 130, 20);
    delay(200);
  } else if (digitalRead(BUTTON_PIN2) == LOW) { // Button is pressed (HIGH when using pull-down)
  
    uint8_t active_motor_indices[NUM_MOTORS];
    uint8_t active_pwm_values[NUM_MOTORS];
    uint16_t active_encoder_positions[NUM_MOTORS];
    // uint8_t active_directions[NUM_MOTORS];
    uint8_t active_motor_count = 0;

    // Iterate through all possible motor indices
    for (uint8_t i = 0; i < NUM_MOTORS; ++i) {
      // Use the motor_mask to check if this motor is active
      if (i == 3) {
        
        // If the motor is active, store its data in our temporary arrays
        active_motor_indices[active_motor_count] = i;
        active_pwm_values[active_motor_count] = 130;
        active_encoder_positions[active_motor_count] = 200;
        
        // Extract the direction bit for this motor
        // Assuming a direction of 1 means CW and 0 means CCW
        // active_directions[active_motor_count] = 0;
        
        // Increment the counter for the number of active motors
        active_motor_count++;
      }
    }

    // Now, call your rotateMotors function with the dynamically created arrays and count
    if (active_motor_count > 0) {
      setLedPins(1,0,0);
      motors_controller.rotateMotorsSimultaneously(active_motor_indices,
                                      active_pwm_values,
                                      active_encoder_positions,
                                      // active_directions,
                                      active_motor_count);
      turnOffLeds();
    }


    // motors_controller.rotateMotorCCW(5, 70, 100);
    // delay(200);
    // motors_controller.rotateMotorCW(5, 70, 50);
    delay(200);
  }

  // Check if enough bytes for a complete message are available
  if (Serial1.available() >= message_size) {
    // Read the incoming bytes directly into the 'incomingMessage' struct
    // Serial.readBytes() is a blocking function. It will wait until 
    // it reads sizeof(struct_message) bytes or a timeout occurs.
    Serial1.readBytes((uint8_t*)&message_holder, message_size);

    // Call our processing function with the received message
    processMotorInstruction(message_holder);
  }

  // delay(100);  // Adjust delay as needed
}

void setLedPins(uint8_t red_state, uint8_t green_state, uint8_t blue_state) {
  digitalWrite(RED_LED, red_state); // set the value of the error led
  digitalWrite(GREEN_LED, green_state); // set the value of the green led
  digitalWrite(BLUE_LED, blue_state); // set the value of the blue led
}

// Function to turn off all LEDs
void turnOffLeds() {
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(BLUE_LED, LOW);
}

// Function to process the received message. This acts as our callback.
void processMotorInstruction(const struct_message& message) {

  // Create temporary arrays to hold the data for the selected motors.
  // The size is NUM_MOTORS because at worst, all motors could be selected.
  uint8_t active_motor_indices[NUM_MOTORS];
  uint8_t active_pwm_values[NUM_MOTORS];
  uint16_t active_encoder_positions[NUM_MOTORS];
  // uint8_t active_directions[NUM_MOTORS];
  uint8_t active_motor_count = 0;

  // Iterate through all possible motor indices
  for (uint8_t i = 0; i < NUM_MOTORS; ++i) {
    // Use the motor_mask to check if this motor is active
    if ((message_holder.motor_mask >> i) & 0x01) {
      
      // If the motor is active, store its data in our temporary arrays
      active_motor_indices[active_motor_count] = i;
      active_pwm_values[active_motor_count] = message_holder.motor_pwms[i];
      active_encoder_positions[active_motor_count] = message_holder.encoder_positions[i];
      
      // Extract the direction bit for this motor
      // Assuming a direction of 1 means CW and 0 means CCW
      // active_directions[active_motor_count] = (message_holder.motor_dirs >> i) & 0x01;
      
      // Increment the counter for the number of active motors
      active_motor_count++;
    }
  }

  // Now, call your rotateMotors function with the dynamically created arrays and count
  if (active_motor_count > 0) {
    setLedPins(1,0,0);
    motors_controller.rotateMotorsSimultaneously(active_motor_indices,
                                    active_pwm_values,
                                    active_encoder_positions,
                                    // active_directions,
                                    active_motor_count);
    turnOffLeds();
  } else {
    Serial.println("No motors selected in the message mask.");
  }

  // motors_controller.rotateMotorCCW(2, 100, 50);


  // delay(1000);
  // turnOffLeds();
}
