#ifndef STATEMACHINE_H
#define STATEMACHINE_H

#include <functional>

enum class DeviceState {
  ADVERTISING,        // Disconnected, advertising
  CONNECTED_STANDBY,  // Connected but idle (waiting for start command)
  ACTIVE              // Connected and sensing/sending data
};

class StateMachine {
public:
  using StateChangeCallback = std::function<void(DeviceState)>;

  StateMachine();
  void begin();
  void update();

  DeviceState state() const;

  void onConnected();
  void onDisconnected();
  
  // External control
  void start(); // Standby -> Active
  void stop();  // Active -> Standby
  
  void setOnStateChange(StateChangeCallback cb);

private:
  DeviceState _state;
  StateChangeCallback _onStateChange;

  void enterState(DeviceState s);
};

#endif // STATEMACHINE_H