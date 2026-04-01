#include <esp_now.h>
#include <WiFi.h>

// Define the number of motors (must match receiver)
const int num_motors = 8;

// IMPORTANT: Replace with the MAC address of your hand's ESP32 receiver.
// You can find it by running WiFi.macAddress() on the receiver ESP32.
uint8_t receiverAddress[] = {0x24, 0x62, 0xAB, 0xDC, 0x2F, 0xBC};

// Structure to send data
// MUST match the receiver's structure (circuit_esp_wifi_code)
typedef struct struct_message {
  uint8_t motor_mask;
  uint8_t motor_pwms[num_motors];
  uint16_t encoder_positions[num_motors]; // 0-255 normalized position (0 = full CCW, 255 = full CW)
} struct_message;
struct_message message_holder;

esp_now_peer_info_t peerInfo;

// Motor index mapping:
//   0 = Finger 1 (index)
//   1 = Finger 2 (middle)
//   2 = Finger 3 (ring)
//   3 = Finger 4 (little)
//   4 = Thumb
//   5 = Wrist yaw (ulnar/radial deviation)
//   6 = Wrist roll (pronation/supination)

// Helper function to send a command to the hand
void sendCommand() {
  esp_err_t result = esp_now_send(receiverAddress, (uint8_t *) &message_holder, sizeof(message_holder));
  if (result == ESP_OK) {
    Serial.println("Sent with success");
  } else {
    Serial.println("Error sending the data");
  }
}

// Callback function that will be called when data is sent
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("\r\nLast Packet Send Status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}

void setup() {
  // Init Serial Monitor
  Serial.begin(115200);

  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Register for a send callback function
  esp_now_register_send_cb(OnDataSent);

  // Register the peer
  memcpy(peerInfo.peer_addr, receiverAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  // Add peer
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Failed to add peer");
    return;
  }

  // --- Example: Flex finger 4 (little) to 50% of its range ---

  // Clear all fields
  message_holder.motor_mask = 0;
  for (int i = 0; i < num_motors; i++) {
    message_holder.motor_pwms[i] = 0;
    message_holder.encoder_positions[i] = 0;
  }

  // Select motor 3 (finger 4 - little finger)
  message_holder.motor_mask |= (1 << 3);
  message_holder.motor_pwms[3] = 140;           // PWM speed (0-255)
  message_holder.encoder_positions[3] = 128;     // Target position: 128 = ~50% of calibrated range

  sendCommand();
}

void loop() {
  // Add your control logic here.
  // For example, read from Serial to send commands interactively,
  // or integrate with a sensor interface.
}
