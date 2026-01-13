
#ifndef SENSOR_H
#define SENSOR_H

#include <Arduino.h>
#include <cstdint>

class Sensor {
public:
  Sensor(uint8_t pin);
  void begin();
  void end();

  // CSC accessors
  uint32_t getCumulativeRevs() const;
  uint16_t getLastEventTimeCSC() const;

  void setPulsesPerRevolution(unsigned int p);
  unsigned int getPulsesPerRevolution() const;

private:
  uint8_t _pin;
  bool _running;
  unsigned int _pulsesPerRevolution;

  // CSC fields
  volatile uint32_t _cumulativeRevs;
  volatile uint16_t _lastEventTimeCSC;

  static Sensor* _instance;
  static void IRAM_ATTR handlePulse();
  void onPulse();
};

#endif // SENSOR_H