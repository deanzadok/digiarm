#include <esp_now.h>
#include <WiFi.h>

#define RED_LED 15 // macro for red led color
#define GREEN_LED 2 // macro for green led color
#define BLUE_LED 4 // macro for blue led color

#define BUTTON_PIN3 12 // macro for button #1
#define BUTTON_PIN4 13 // macro for button #1

#define SERIAL_RX_PIN 16 // Rx pin
#define SERIAL_TX_PIN 17 // Tx pin

const uint8_t num_motors = 8;
// uint8_t selected_motor = 0;

HardwareSerial SerialPort(2); // Use Serial2 (Rx2, Tx2)

// Structure to receive data
// MUST match the sender's structure
typedef struct struct_message {
  uint8_t motor_mask;
  // uint8_t motor_dirs;
  uint8_t motor_pwms[num_motors];
  uint16_t encoder_positions[num_motors]; // Changed to an integer for the counter
} struct_message;
struct_message message_holder;

// Functions declaration
// void setLedPins(uint8_t red_state, uint8_t green_state, uint8_t blue_state);
void setLedByMotorIndex(uint8_t motor_idx);
void turnOffLeds();

// Callback function that will be called when data is received
void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&message_holder, incomingData, sizeof(message_holder));
  
  Serial.println("--- Message Received ---");
  Serial.printf("Motor Mask: %d \n", message_holder.motor_mask);
  // Serial.printf("Motor PWM: %.2f \n", message_holder.motor_pwm);
  // Serial.printf("Motor Directions: %.2f \n", message_holder.motor_dirs);
  // Serial.printf("Motor Encoder Delta: %d \n", message_holder.motor_encoder_delta);
  Serial.println("------------------------");

  // --- Send the received struct_message over SerialPort ---
  SerialPort.write((uint8_t *)&message_holder, sizeof(message_holder));
  Serial.println("struct_message sent over SerialPort.");

  // --- RGB LED Control Logic ---
  setLedByMotorIndex(2);
  delay(100);  // Adjust delay as needed
  turnOffLeds();
}

void setup() {
  // Initialize Serial Monitor
  Serial.begin(115200);
  SerialPort.begin(115200, SERIAL_8N1, SERIAL_RX_PIN, SERIAL_TX_PIN); // Rx2, Tx2 pins, baud rate, etc.

  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Set LED pins as OUTPUT
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);
  
  // set button events
  pinMode(BUTTON_PIN3, INPUT_PULLUP); // Use INPUT_PULLUP for a button connected to ground
  pinMode(BUTTON_PIN4, INPUT_PULLUP); // Use INPUT_PULLUP for a button connected to ground

  // Ensure all LEDs are off initially
  turnOffLeds();

  // Initialize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  
  // Register for a receive callback function
  esp_now_register_recv_cb(OnDataRecv);
}
 
void loop() {

  if (digitalRead(BUTTON_PIN3) == LOW) { // Button is pressed (HIGH when using pull-down)

    uint8_t selected_motor = 5;
    setLedByMotorIndex(selected_motor);

    // Example: Select only motor 2
    // We use bitwise OR to set the bits for the motors we want to select
    message_holder.motor_mask = 0; // Start with no motors selected
    message_holder.motor_mask |= (1 << selected_motor); // Select motor F4
    // Populate data for all motors (even the unselected ones)
    for (int i = 0; i < num_motors; i++) {
      // For demonstration, let's just use simple patterns for data
      // message_holder.motor_dirs |= (0 << i);  // Direction 0 - extend
      message_holder.motor_pwms[i] = 0;
      message_holder.encoder_positions[i] = 0;
    }
    // message_holder.motor_dirs |= (1 << 2); // Direction 1 - flexs
    message_holder.motor_pwms[selected_motor] = 100;
    message_holder.encoder_positions[selected_motor] = 120;

    SerialPort.write((uint8_t *)&message_holder, sizeof(message_holder));

    delay(1000);

  } else if (digitalRead(BUTTON_PIN4) == LOW) {

    uint8_t selected_motor = 1;
    setLedByMotorIndex(selected_motor);

    // Example: Select only motor 2
    // We use bitwise OR to set the bits for the motors we want to select
    message_holder.motor_mask = 0; // Start with no motors selected
    message_holder.motor_mask |= (1 << selected_motor); // Select motor F2
    // Populate data for all motors (even the unselected ones)
    for (int i = 0; i < num_motors; i++) {
      // For demonstration, let's just use simple patterns for data
      // message_holder.motor_dirs |= (0 << i);  // Direction 0 - extend
      message_holder.motor_pwms[i] = 0;
      message_holder.encoder_positions[i] = 0;
    }
    // message_holder.motor_dirs |= (0 << 2); // Direction 1 - flexs
    message_holder.motor_pwms[selected_motor] = 100;
    message_holder.encoder_positions[selected_motor] = 200;

    SerialPort.write((uint8_t *)&message_holder, sizeof(message_holder));

    delay(1000);

  }
  setLedByMotorIndex(0);
}

void setLedByMotorIndex(uint8_t motor_idx) {

  // convert motor index to 3 bits to turn RGB led accordingly
  bool bit1 = (motor_idx & 1) != 0;      // least significant bit (LSB)
  bool bit2 = (motor_idx & 2) != 0;
  bool bit3 = (motor_idx & 4) != 0;      // most significant bit (MSB)

  digitalWrite(RED_LED, bit1); // set the value of the error led
  digitalWrite(GREEN_LED, bit2); // set the value of the green led
  digitalWrite(BLUE_LED, bit3); // set the value of the blue led
}

// Function to turn off all LEDs
void turnOffLeds() {
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(BLUE_LED, LOW);
}