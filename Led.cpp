#include "Led.h"

LedController::LedController(uint8_t pin, bool activeLow): _pin(pin), _activeLow(activeLow), _mode(LED_OFF), _onMs(100), _offMs(900), _lastToggleMs(0), _stateOn(false), _transientRemaining(0), _transientOnMs(140), _transientOffMs(140) {}

void LedController::begin() {
  pinMode(_pin, OUTPUT);
  _stateOn = false;
  digitalWrite(_pin, (_activeLow ? HIGH : LOW));
}

void LedController::setMode(LedMode mode) {
  _mode = mode;
  _lastToggleMs = millis();
  switch (_mode) {
    case LED_OFF:
      _stateOn = false;
      digitalWrite(_pin, (_activeLow ? HIGH : LOW));
      break;
    case LED_ON:
      _stateOn = true;
      digitalWrite(_pin, (_activeLow ? LOW : HIGH));
      break;
    case LED_BLINK_PERIODIC:
      _stateOn = false;
      digitalWrite(_pin, (_activeLow ? HIGH : LOW));
      break;
    case LED_TRANSIENT_BLINK:
      break;
  }
}

void LedController::setPeriodicTiming(unsigned long onMs, unsigned long offMs) {
  _onMs = onMs;
  _offMs = offMs;
}

void LedController::triggerTransientBlink(int count, unsigned long onMs, unsigned long offMs) {
  _transientRemaining = count * 2; // on + off counts
  _transientOnMs = onMs;
  _transientOffMs = offMs;
  _mode = LED_TRANSIENT_BLINK;
  _stateOn = false;
  _lastToggleMs = millis();
}

void LedController::update(unsigned long now) {
  switch (_mode) {
    case LED_OFF:
    case LED_ON:
      // nothing to do
      break;
    case LED_BLINK_PERIODIC: {
      unsigned long elapsed = now - _lastToggleMs;
      unsigned long interval = _stateOn ? _onMs : _offMs;
      if (elapsed >= interval) {
        _stateOn = !_stateOn;
        _lastToggleMs = now;
        digitalWrite(_pin, (_activeLow ? (!_stateOn ? HIGH : LOW) : (_stateOn ? HIGH : LOW)));
      }
      break;
    }
    case LED_TRANSIENT_BLINK: {
      if (_transientRemaining <= 0) {
        // finished transient, go to OFF
        setMode(LED_OFF);
        break;
      }
      unsigned long elapsed = now - _lastToggleMs;
      bool isOnPhase = (_transientRemaining % 2 == 0); // even = about to go on
      unsigned long interval = isOnPhase ? _transientOnMs : _transientOffMs;
      if (elapsed >= interval) {
        _stateOn = !_stateOn;
        _lastToggleMs = now;
        _transientRemaining--;
        digitalWrite(_pin, (_activeLow ? (!_stateOn ? HIGH : LOW) : (_stateOn ? HIGH : LOW)));
      }
      break;
    }
  }
}