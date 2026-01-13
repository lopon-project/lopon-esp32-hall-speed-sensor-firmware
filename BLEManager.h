#ifndef BLEMANAGER_H
#define BLEMANAGER_H

#include <functional>
#include <NimBLEDevice.h>
#include <cstdint>
#include "StateMachine.h"

class BLEManager {
public:
  using PulsesCallback = std::function<void(unsigned int)>;

  BLEManager();
  void begin(StateMachine* sm);

  // Sending CSC Measurement (only wheel data)
  void notifyCSC(uint32_t cumulativeRevs, uint16_t lastEventTime);

  void setPulsesCallback(PulsesCallback cb);
  
  // Handlers for config
  void handlePulsesPerRev(unsigned int p);
  
  // Handlers for commands
  void requestStart();
  void requestStop();

  // Acknowledge config with a single byte code (0=OK, 1=Error, etc)
  void notifyConfigResponsePublic(uint8_t responseCode);

private:
  NimBLEServer* _pServer;
  NimBLECharacteristic* _pDataChar;
  NimBLECharacteristic* _pConfigChar;
  NimBLECharacteristic* _pConfigRespChar;
  StateMachine* _stateMachine;
  
  PulsesCallback _pulsesCb;

  void setupBLE();
};

#endif // BLEMANAGER_H