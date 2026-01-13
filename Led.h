#ifndef LED_H
#define LED_H

#include <Arduino.h>

enum LedMode {
  LED_OFF,
  LED_ON,
  LED_BLINK_PERIODIC,
  LED_TRANSIENT_BLINK
};

class LedController {
public:
  LedController(uint8_t pin, bool activeLow = true);
  void begin();
  void update(unsigned long now);

  // Set steady on/off or periodic blink
  void setMode(LedMode mode);
  void setPeriodicTiming(unsigned long onMs, unsigned long offMs);

  // Trigger a transient blink sequence (e.g., 2 quick blinks)
  void triggerTransientBlink(int count, unsigned long onMs, unsigned long offMs);

private:
  uint8_t _pin;
  bool _activeLow;
  LedMode _mode;

  // periodic settings
  unsigned long _onMs;
  unsigned long _offMs;
  unsigned long _lastToggleMs;
  bool _stateOn;

  // transient blink settings
  int _transientRemaining;
  unsigned long _transientOnMs;
  unsigned long _transientOffMs;
};

#endif // LED_H