#include "Sensor.h"

Sensor* Sensor::_instance = nullptr;

Sensor::Sensor(uint8_t pin)
: _pin(pin), _running(false), _pulsesPerRevolution(1), 
  _cumulativeRevs(0), _lastEventTimeCSC(0)
{
  _instance = this;
}

void IRAM_ATTR Sensor::handlePulse() {
  if (!Sensor::_instance) return;
  Sensor::_instance->onPulse();
}

void Sensor::onPulse() {
  unsigned long now = micros();

  _cumulativeRevs++;
  _lastEventTimeCSC = (uint16_t)(((uint64_t)now * 1024) / 1000000);
}

uint32_t Sensor::getCumulativeRevs() const {
  uint32_t v;
  noInterrupts();
  v = _cumulativeRevs;
  interrupts();
  return v;
}

uint16_t Sensor::getLastEventTimeCSC() const {
  uint16_t v;
  noInterrupts();
  v = _lastEventTimeCSC;
  interrupts();
  return v;
}

void Sensor::begin() {
  if (_running) return;
  pinMode(_pin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(_pin), Sensor::handlePulse, RISING);
  _running = true;
}

void Sensor::end() {
  if (!_running) return;
  detachInterrupt(digitalPinToInterrupt(_pin));
  _running = false;
}

void Sensor::setPulsesPerRevolution(unsigned int p) {
  if (p > 0) _pulsesPerRevolution = p;
}

unsigned int Sensor::getPulsesPerRevolution() const {
  return _pulsesPerRevolution;
}