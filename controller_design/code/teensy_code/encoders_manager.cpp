// encoders_manager.cpp (Source file)
#include "encoders_manager.h"

EncodersManager::EncodersManager() {

  // Initialize SPI
  SPI.begin();
  SPI.setClockDivider(SPI_CLOCK_DIV2); // Set SPI clock speed (optional)

  for (int i = 0; i < num_pins; i++) {
    pinMode(enc_pins[i], OUTPUT);
    digitalWrite(enc_pins[i], HIGH); // Make sure all chip selects are deactivated
  }

  // initialize encoders buffer
  for (int i = 0; i < NUM_ENCODERS; i++) { // 9 motors
    for (int j = 0; j < BUFFER_SIZE; j++) { // 5 values for each buffer
      // Assign the corresponding value from base_values to each element
      encoder_buffer[i][j] = encoder_init_values[j];
    }
  }

  // initialize encoders for reading
  for (int i = 0; i < NUM_ENCODERS; i++) {
    initEncoder(i);
  }
}

void EncodersManager::initEncoder(int encoder_idx) {

  selectEncoder(encoder_idx);
  
  // Send command to reset the encoder
  SPI.transfer(0x00);  // Reset command (check datasheet for exact command)
  delay(10);  // Wait for reset to complete
  
  deselectEncoder();
}

void EncodersManager::selectEncoder(int encoder_idx) {

  // convert encoder index to 4 bits to communicate 74HC154DW_6V
  bool bit1 = (encoder_idx & 1) != 0;      // least significant bit (LSB)
  bool bit2 = (encoder_idx & 2) != 0;
  bool bit3 = (encoder_idx & 4) != 0;
  bool bit4 = (encoder_idx & 8) != 0;      // most significant bit (MSB)

  // Select the encoder
  digitalWrite(enc_pins[0], bit1);
  digitalWrite(enc_pins[1], bit2);
  digitalWrite(enc_pins[2], bit3);
  digitalWrite(enc_pins[3], bit4);
}

void EncodersManager::deselectEncoder() {

  // Select the encoder
  digitalWrite(enc_pins[0], HIGH);
  digitalWrite(enc_pins[1], HIGH);
  digitalWrite(enc_pins[2], HIGH);
  digitalWrite(enc_pins[3], HIGH);
}


long EncodersManager::readEncoder(int encoder_idx) {

  selectEncoder(encoder_idx);

  // Send command to read the encoder position (refer to datasheet for exact read command)
  // SPI.transfer(0x50);  // Example read position command (check datasheet)
  SPI.transfer(0x60);  // Example read position command (check datasheet)

  // read the position data (typically 4 bytes)
  byte highByte = SPI.transfer(0x00);
  byte midHighByte = SPI.transfer(0x00);
  byte midLowByte = SPI.transfer(0x00);
  byte lowByte = SPI.transfer(0x00);

  deselectEncoder();

  // combine the bytes into a single long integer
  long position = ((long)highByte << 24) | ((long)midHighByte << 16) | ((long)midLowByte << 8) | (long)lowByte;

  // print encoder value for debugging
  Serial.print("Encoder ");
  Serial.print(encoder_idx);
  Serial.print(": ");
  Serial.println(position);

  // only relate if the reading is not corrupted
  if (abs(position) < CORRUPTED_READING_THRESHOLD) {
    addReadingToBuffer(encoder_idx, position);
    return position;
  } else {
    Serial.println("CORRUPTED READING! Removed from buffer.");
    return encoder_buffer[encoder_idx][0];
  }
}

void EncodersManager::addReadingToBuffer(int encoder_idx, long encoder_reading) {
  // Shift the existing elements back
  for (int i = BUFFER_SIZE - 1; i > 0; i--) {
    encoder_buffer[encoder_idx][i] = encoder_buffer[encoder_idx][i - 1];
  }

  // Add the new message to the front
  encoder_buffer[encoder_idx][0] = encoder_reading;
}

void EncodersManager::resetBuffer() {

  // initialize encoders buffer
  for (int i = 0; i < NUM_ENCODERS; i++) { // 9 motors
    for (int j = 0; j < BUFFER_SIZE; j++) { // 5 values for each buffer
      // Assign the corresponding value from base_values to each element
      encoder_buffer[i][j] = encoder_init_values[j];
    }
  }
}

bool EncodersManager::isMotorStuck(int encoder_idx) {

  int first_value = encoder_buffer[encoder_idx][0];
  for (int i = 1; i < BUFFER_SIZE; i++) {
    if (abs(encoder_buffer[encoder_idx][i] - first_value) > ENCODER_THRESHOLD) {
      return false; // found a different value
    }
  }

  return true; // all values were identical
}