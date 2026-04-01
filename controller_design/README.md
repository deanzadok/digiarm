# DigiArm — Controller Design

<img src="control_pic_resized.jpg" alt="DigiArm controller circuit — ESP32 and Teensy 4.1 mounted in 3D-printed housing" width="600"/>

*The DigiArm controller circuit: ESP32 (left) and Teensy 4.1 (right) mounted in a 3D-printed housing, with motor and encoder wiring connected to the hand.*

This folder contains the firmware and 3D-printable housings for the DigiArm control system. The controller operates 7 motors (4 fingers, 1 thumb, 2 wrist axes) using closed-loop position control with incremental encoders.

## System Architecture

The control system consists of three components communicating wirelessly:

```
[Transmitter ESP32]  --ESP-NOW-->  [Receiver ESP32]  --Serial-->  [Teensy 4.1]
   (input device)                  (on the hand)                  (motor controller)
```

1. An **external ESP32** (the transmitter) sends motor commands wirelessly via ESP-NOW.
2. A **receiver ESP32** on the hand receives the commands and forwards them over Serial (115200 baud) to the Teensy.
3. A **Teensy 4.1** on the hand performs closed-loop motor control — reading encoder positions via SPI and driving motors with PWM.

The system operates at 7.4V using two rechargeable 3.7V batteries.

## Message Protocol

All three components share the same message struct:

```c
typedef struct struct_message {
  uint8_t motor_mask;                  // Bitmask: which motors to actuate
  uint8_t motor_pwms[8];              // PWM speed for each motor (0-255)
  uint16_t encoder_positions[8];      // Target position for each motor (0-255 normalized)
} struct_message;
```

- **`motor_mask`** — Each bit selects a motor (bit 0 = motor 0, bit 1 = motor 1, etc.). Only motors with their bit set will be actuated.
- **`motor_pwms`** — The PWM speed (0-255) for the motion. Higher values = faster movement.
- **`encoder_positions`** — The target position as a normalized value where 0 = full CCW (extended) and 255 = full CW (flexed), relative to the calibrated range of each motor.

### Motor Index Mapping

| Index | Motor | Description |
|-------|-------|-------------|
| 0 | Finger 1 | Index finger |
| 1 | Finger 2 | Middle finger |
| 2 | Finger 3 | Ring finger |
| 3 | Finger 4 | Little finger |
| 4 | Thumb | Single DOF thumb |
| 5 | Wrist yaw | Ulnar/radial deviation |
| 6 | Wrist roll | Pronation/supination |

## Contents

### `circuits_design/` — Circuit Schematics

We designed and manufactured our own custom circuit boards for the DigiArm. The schematics are provided here so you can either reproduce our design or use them as a reference to design your own circuit.

- `circuit_design_for_ESP32.pdf` — Wiring diagram for the ESP32 receiver board
- `circuit_design_for_Teensy41.pdf` — Wiring diagram for the Teensy 4.1 motor controller board

### `code/` — Firmware

#### `esp_code/` — Receiver ESP32 (on the hand)

Receives motor commands via ESP-NOW and forwards them to the Teensy over Serial2 (pins 16/17). Also has an RGB LED (pins 15/2/4) for status indication and two physical buttons (pins 12/13) for manual testing.

**Upload to:** The ESP32 board mounted on the hand.

#### `teensy_code/` — Teensy 4.1 Motor Controller (on the hand)

The main motor controller firmware. This is where the closed-loop control happens.

**Files:**
- `circuit_teensy_code.ino` — Main sketch. Listens for commands on Serial1, processes them, and dispatches motor movements. Button 1 triggers calibration, Button 2 is for manual testing.
- `motors_driver.h/cpp` — Low-level motor control. Drives 7 motors via PWM (pins 2-8) and direction (pins 17-23) signals, with a shared enable pin (28).
- `encoders_manager.h/cpp` — Reads 7 incremental encoders via SPI using a 4-bit MUX (74HC154DW, select pins 24-27). Maintains a 5-reading buffer per encoder for stuck detection (if all 5 readings are within a threshold of 5, the motor is considered stuck).
- `motors_controller.h/cpp` — High-level motion control:
  - **Calibration:** On startup (triggered by Button 1), each motor group is driven CW then CCW until stuck to discover its full range. The calibration order is: fingers (0-3 simultaneously), thumb (4), wrist yaw (5), wrist roll (6). After calibration, positions are normalized so 0 = full CCW edge and max = full CW edge.
  - **Position control:** `rotateMotorsSimultaneously()` moves multiple motors in parallel. For each motor, it computes the target encoder position from the normalized 0-255 value, determines the required direction (CW or CCW), starts the motor, and monitors the encoder in a blocking loop until the target is reached or the motor gets stuck.
  - **Safety:** Motors are stopped immediately when stuck is detected, and a directional flag prevents further movement in that direction until the opposite direction is driven.

**Upload to:** The Teensy 4.1 board mounted on the hand.

#### `transmit_example/` — Example Transmitter (external ESP32)

A minimal example showing how to send commands to the hand wirelessly. Sends a single command to flex the little finger to 50% of its range.

**Important:** You must replace the `receiverAddress` MAC address with your hand's ESP32 MAC address. You can find it by running `WiFi.macAddress()` on the receiver ESP32.

**Upload to:** Any external ESP32 that you want to use as an input device / controller.

### `controller_hand_socket/` — 3D-Printable Controller Housings

STL files for the housings that hold the electronics on the hand/arm:

| Part | Description |
|------|-------------|
| `esp_housing.STL` | Housing for the ESP32 board |
| `esp_cover.STL` | Cover for the ESP32 housing |
| `teensy_housing.STL` | Housing for the Teensy 4.1 board |
| `teensy_cover.STL` | Cover for the Teensy housing |
| `teensy_button_hat.STL` | Button cap for the Teensy housing |
| `teensy_switch_hat.STL` | Switch cap for the Teensy housing |
| `battery_cover_v2_tray.STL` | Battery tray for two 3.7V batteries |
| `battery_cover_v2_lid.STL` | Lid for the battery tray |

## Getting Started

1. **Print** the controller housings from `controller_hand_socket/`.
2. **Wire** the motors, encoders, and boards according to the circuit schematics in `circuits_design/` and the pin mappings in the code.
3. **Upload** `code/teensy_code/` to the Teensy 4.1 using the Arduino IDE (requires Teensyduino).
4. **Upload** `code/esp_code/` to the receiver ESP32 using the Arduino IDE.
5. **Power on** the system and press Button 1 on the Teensy housing to run calibration. Hold the hand upright and keep clear of moving parts during calibration.
6. **Upload** `code/transmit_example/` to an external ESP32 (updating the MAC address) to test sending commands.

## Contact

For questions or issues, please open a GitHub issue or contact Dean Zadok at [deanzadok@campus.technion.ac.il](mailto:deanzadok@campus.technion.ac.il).
