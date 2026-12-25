// Locker shake sensor: a puck on a locker or cupboard that tells the home receiver or a LoRaWAN
// gateway when somebody moves, knocks or opens it. A convenience, not a burglar alarm. For a Seeed
// XIAO nRF52840 Sense, whose accelerometer is built in, with a Wio-SX1262 radio.
#include "sensor_node.h"

#include "locker_watch.h"
#include "wake_up.h"

constexpr uint32_t CHECK_EVERY_MS = 60000;  // how often the accelerometer is checked, or tried again
constexpr uint8_t FAULT_AFTER = 3;          // failed checks in a row before it says that it needs checking

struct State {
  bool disturbed, fault;
  uint16_t times;
  bool operator!=(const State& o) const { return disturbed != o.disturbed || fault != o.fault || times != o.times; }
};

LockerWatch watch;
State sent = {}, told = {};  // what the last report said, and what is known to have arrived
bool feeling = false;        // the accelerometer runs with the limit below
uint8_t limitNow = 0;
uint8_t failedChecks = 0;
uint32_t lastCheck = 0;

State stateNow() { return {watch.disturbed(), failedChecks >= FAULT_AFTER, watch.times()}; }

// Starts the accelerometer, and starts it again if it stopped or the sensitivity was changed.
void keepFeeling() {
  const uint8_t wanted = wakeSteps(setting(sensorlink::kSensitivity));
  const bool changed = wanted != limitNow;
  if (!changed && millis() - lastCheck < CHECK_EVERY_MS) return;
  lastCheck = millis();
  if (feeling && !changed && wakeup::healthy(wanted)) {
    failedChecks = 0;
    return;
  }
  limitNow = wanted;
  feeling = wakeup::start(wanted);
  if (feeling) failedChecks = 0;
  else if (failedChecks < FAULT_AFTER) failedChecks++;
}

bool onCharger() { return NRF_POWER->USBREGSTATUS & POWER_USBREGSTATUS_VBUSDETECT_Msk; }

void prepareSensor() {
  // Charge at 100 mA in place of 50, so that a 1000 mAh cell is full after a night on the charger.
  pinMode(PIN_CHARGING_CURRENT, OUTPUT);
  digitalWrite(PIN_CHARGING_CURRENT, LOW);
  pinMode(PIN_PDM_PWR, OUTPUT);  // the board's microphone is never used, so it stays off
  digitalWrite(PIN_PDM_PWR, LOW);
  watch.settle(millis());
}

// sensor_node.h asks this every second while the sensor sleeps.
bool reportNow() {
  keepFeeling();
  bool answers = true;
  const bool moved = feeling && wakeup::moved(answers);
  if (!answers) feeling = false;  // keepFeeling() starts it again at its next check
  const uint32_t now = millis();
  if (onCharger()) watch.settle(now);
  watch.look(moved, now, setting(sensorlink::kHoldMin) * 60000UL);
  return stateNow() != told;
}

void measure(sensorlink::Report& report, float) {
  sent = stateNow();
  report.values.add(sensorlink::kDisturbed, sent.disturbed);
  report.values.add(sensorlink::kCount, sent.times);
  if (sent.fault) report.values.add(sensorlink::kSensorFault, 1);
}

void reported(bool delivered) {
  if (!delivered) return;
  told = sent;
  watch.heard(sent.disturbed, sent.times);
}

void setup() { beginNode(); }
void loop() { runNode(); }
