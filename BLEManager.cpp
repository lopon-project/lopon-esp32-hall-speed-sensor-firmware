#include "BLEManager.h"
#include "Constants.h"
#include <Arduino.h>

class ServerCallbacks: public NimBLEServerCallbacks {
public:
  ServerCallbacks(StateMachine* sm): _sm(sm) {}
  void onConnect(NimBLEServer* pServer, NimBLEConnInfo& connInfo) override {
    SERIAL_PRINTLN("BLE: Client connected");
    SERIAL_PRINT("Conn handle: "); SERIAL_PRINTLN(connInfo.getConnHandle());
    if (_sm) _sm->onConnected();
  }
  void onDisconnect(NimBLEServer* pServer, NimBLEConnInfo& connInfo, int reason) override {
    SERIAL_PRINTLN("BLE: Client disconnected");
    if (_sm) _sm->onDisconnected();
    NimBLEDevice::startAdvertising();
    SERIAL_PRINTLN("BLE: Advertising restarted");
  }
private:
  StateMachine* _sm;
};

class ConfigCallbacks : public NimBLECharacteristicCallbacks {
public:
  ConfigCallbacks(BLEManager* mgr): _mgr(mgr) {}
  void onWrite(NimBLECharacteristic* pCharacteristic, NimBLEConnInfo& connInfo) override {
    std::string val = pCharacteristic->getValue();
    if (val.length() == 0) return;

    const uint8_t* data = (const uint8_t*)val.data();
    uint8_t type = data[0];
    
    // Packet Type 1: Config [1][ppr_lo][ppr_hi]
    // [1][4][0] -> PPR=4
    if (type == 1) {
      uint16_t ppr = 1;
      if (val.length() >= 3) {
         ppr = data[1] | (data[2] << 8);
      }
      SERIAL_PRINT("BLE Config Received: PPR="); SERIAL_PRINTLN(ppr);
      if (_mgr) {
        _mgr->handlePulsesPerRev(ppr);
        _mgr->notifyConfigResponsePublic(0x00);
      }
      return;
    } 
    
    // Packet Type 2: Command [2][cmd]
    // 1=Start, 2=Stop
    else if (type == 2 && val.length() >= 2) {
      uint8_t cmd = data[1];
      SERIAL_PRINT("BLE Command: "); SERIAL_PRINTLN(cmd);
      
      if (_mgr) {
        bool success = false;
        switch (cmd) {
          case 1: _mgr->requestStart(); success = true; break;
          case 2: _mgr->requestStop(); success = true; break;
          default: SERIAL_PRINTLN("Unknown command"); success = false; break;
        }
        _mgr->notifyConfigResponsePublic(success ? 0x00 : 0x01);
      }
      return;
    }
    
    SERIAL_PRINTLN("Unknown packet");
    if (_mgr) _mgr->notifyConfigResponsePublic(0x01);
  }
private:
  BLEManager* _mgr;
};

BLEManager::BLEManager(): _pServer(nullptr), _pDataChar(nullptr), _pConfigChar(nullptr), _pConfigRespChar(nullptr), _stateMachine(nullptr), _pulsesCb(nullptr) {}

void BLEManager::begin(StateMachine* sm) {
  _stateMachine = sm;
  setupBLE();
}

void BLEManager::requestStart() {
  if (_stateMachine) _stateMachine->start();
}

void BLEManager::requestStop() {
  if (_stateMachine) _stateMachine->stop();
}

void BLEManager::notifyConfigResponsePublic(uint8_t responseCode) {
  if (_pConfigRespChar) {
    _pConfigRespChar->setValue(&responseCode, 1);
    _pConfigRespChar->notify();
    SERIAL_PRINT("Sent response code: "); SERIAL_PRINTLN(responseCode);
  }
}

void BLEManager::setupBLE() {
  NimBLEDevice::init("ESP32_Hall_Sensor");
  NimBLEDevice::setPower(ESP_PWR_LVL_P9);
  NimBLEDevice::setSecurityAuth(false, false, false);

  _pServer = NimBLEDevice::createServer();
  _pServer->setCallbacks(new ServerCallbacks(_stateMachine));

  NimBLEService *pService = _pServer->createService(SERVICE_UUID);

  _pDataChar = pService->createCharacteristic(
                DATA_CHAR_UUID,
                NIMBLE_PROPERTY::NOTIFY
              );

  _pConfigChar = pService->createCharacteristic(
                CONFIG_CHAR_UUID,
                NIMBLE_PROPERTY::WRITE | NIMBLE_PROPERTY::WRITE_NR
              );
  SERIAL_PRINT("Config characteristic created: "); SERIAL_PRINTLN(CONFIG_CHAR_UUID);
  SERIAL_PRINT("Config properties: 0x"); SERIAL_PRINTLN(_pConfigChar->getProperties(), HEX);
  _pConfigChar->setCallbacks(new ConfigCallbacks(this));

  _pConfigRespChar = pService->createCharacteristic(
                CONFIG_RESP_CHAR_UUID,
                NIMBLE_PROPERTY::NOTIFY
              );

  pService->start();

  NimBLEAdvertising *pAdvertising = NimBLEDevice::getAdvertising();
  NimBLEAdvertisementData advertisementData;
  advertisementData.setFlags(0x06);
  advertisementData.setName("ESP32_Hall");
  pAdvertising->setAdvertisementData(advertisementData);

  NimBLEAdvertisementData scanResponseData;
  scanResponseData.setCompleteServices(NimBLEUUID(SERVICE_UUID));
  pAdvertising->setScanResponseData(scanResponseData);

  pAdvertising->start();
  SERIAL_PRINTLN("BLE Advertising started");
}


// CSC Measurement (Cycling Speed and Cadence), only wheel data
// flags: 0x01, 4 bytes revs, 2 bytes event time (1/1024s)
void BLEManager::notifyCSC(uint32_t cumulativeRevs, uint16_t lastEventTime) {
  uint8_t buf[7];
  buf[0] = 0x01; // flags: only wheel data
  buf[1] = (uint8_t)(cumulativeRevs & 0xFF);
  buf[2] = (uint8_t)((cumulativeRevs >> 8) & 0xFF);
  buf[3] = (uint8_t)((cumulativeRevs >> 16) & 0xFF);
  buf[4] = (uint8_t)((cumulativeRevs >> 24) & 0xFF);
  buf[5] = (uint8_t)(lastEventTime & 0xFF);
  buf[6] = (uint8_t)((lastEventTime >> 8) & 0xFF);
  if (_pDataChar) {
    _pDataChar->setValue(buf, sizeof(buf));
    _pDataChar->notify();
  }
}

void BLEManager::setPulsesCallback(PulsesCallback cb) {
  _pulsesCb = cb;
}

void BLEManager::handlePulsesPerRev(unsigned int p) {
  SERIAL_PRINT("handlePulsesPerRev called with: "); SERIAL_PRINTLN(p);
  if (_pulsesCb) _pulsesCb(p);
}