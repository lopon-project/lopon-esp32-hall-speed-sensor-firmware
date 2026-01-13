#include "StateMachine.h"
#include "Constants.h"
#include <Arduino.h>

StateMachine::StateMachine(): _state(DeviceState::ADVERTISING), _onStateChange(nullptr) {}

void StateMachine::begin() {
  enterState(_state);
}

void StateMachine::update() {
}

DeviceState StateMachine::state() const { return _state; }

void StateMachine::onConnected() {
  if (_state != DeviceState::CONNECTED_STANDBY && _state != DeviceState::ACTIVE) {
    enterState(DeviceState::CONNECTED_STANDBY);
  }
}

void StateMachine::onDisconnected() {
  if (_state != DeviceState::ADVERTISING) {
    enterState(DeviceState::ADVERTISING);
  }
}

void StateMachine::start() {
  if (_state == DeviceState::CONNECTED_STANDBY) {
    enterState(DeviceState::ACTIVE);
  }
}

void StateMachine::stop() {
  if (_state == DeviceState::ACTIVE) {
    enterState(DeviceState::CONNECTED_STANDBY);
  }
}

void StateMachine::setOnStateChange(StateChangeCallback cb) {
  _onStateChange = cb;
}

void StateMachine::enterState(DeviceState s) {
  _state = s;
  if (_onStateChange) _onStateChange(s);
  
  switch (s) {
    case DeviceState::ADVERTISING: SERIAL_PRINTLN("State: ADVERTISING"); break;
    case DeviceState::CONNECTED_STANDBY: SERIAL_PRINTLN("State: CONNECTED_STANDBY"); break;
    case DeviceState::ACTIVE: SERIAL_PRINTLN("State: ACTIVE"); break;
  }
}