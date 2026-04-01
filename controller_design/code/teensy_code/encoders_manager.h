// encoders_manager.h (Header file)
#ifndef ENCODERS_MANAGER_H
#define ENCODERS_MANAGER_H

// #define NUM_ENCODERS 9
#define NUM_ENCODERS 7
#define BUFFER_SIZE 5
#define ENCODER_THRESHOLD 5

#define CORRUPTED_READING_THRESHOLD 9999999

#include <SPI.h>

const int num_pins = 4;
const int enc_pins[] = {24, 25, 26, 27};

const long encoder_init_values[BUFFER_SIZE] = {100, 200, 300, 400, 500};


class EncodersManager {
public:

  long encoder_buffer[NUM_ENCODERS][BUFFER_SIZE];

  EncodersManager(); // Constructor declaration

  // SPI management functions
  void initEncoder(int encoder_idx);
  void selectEncoder(int encoder_idx);
  void deselectEncoder();
  long readEncoder(int encoder_idx);
  void addReadingToBuffer(int encoder_idx, long encoder_reading);
  void resetBuffer();
  bool isMotorStuck(int encoder_idx);
};

#endif // ENCODERS_MANAGER_H