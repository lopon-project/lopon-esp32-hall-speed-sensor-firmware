#include "StateMachine.h"
#include "Sensor.h"
#include "BLEManager.h"
#include "Led.h"
#include "Constants.h"

#define SENSOR_PIN 4
#define LED_PIN 8
// Set to true if your LED is wired active-low (pin LOW turns LED on)
#define LED_ACTIVE_LOW true

// Core components
StateMachine sm;
Sensor sensor(SENSOR_PIN);
BLEManager ble;
LedController led(LED_PIN, LED_ACTIVE_LOW);

void setup() {
  Serial.begin(115200);
  SERIAL_PRINTLN("Starting ESP32 Bike Sensor...");

  led.begin();
  led.setPeriodicTiming(120, 880);

  sm.setOnStateChange([](DeviceState s){
    switch (s) {
      case DeviceState::ADVERTISING:
        led.setPeriodicTiming(120, 880);
        led.setMode(LED_BLINK_PERIODIC);
        sensor.end();
        break;
      case DeviceState::CONNECTED_STANDBY:
        led.setMode(LED_OFF);
        sensor.end();
        break;
      case DeviceState::ACTIVE:
        led.setMode(LED_OFF);
        led.triggerTransientBlink(1, 200, 0);
        sensor.begin();
        break;
    }
  });

  sm.begin();
  ble.begin(&sm);

  ble.setPulsesCallback([](unsigned int p){
    SERIAL_PRINT("Config: pulsesPerRev = "); SERIAL_PRINTLN(p);
    sensor.setPulsesPerRevolution(p);
  });
}

void loop() {
  unsigned long now = millis();

  sm.update();
  led.update(now);

    static uint32_t lastSentRevs = 0;
    static uint16_t lastSentEventTime = 0;
    
    if (sm.state() == DeviceState::ACTIVE) {
      uint32_t cumulativeRevs = sensor.getCumulativeRevs();
      uint16_t lastEventTime = sensor.getLastEventTimeCSC();
      
      if (cumulativeRevs != lastSentRevs) {
        ble.notifyCSC(cumulativeRevs, lastEventTime);
        lastSentRevs = cumulativeRevs;
        
        SERIAL_PRINT("CSC Event: revs="); SERIAL_PRINT(cumulativeRevs);
        SERIAL_PRINT(", time="); SERIAL_PRINTLN(lastEventTime);
      } 
  }

  delay(5);
}