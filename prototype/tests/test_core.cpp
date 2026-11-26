// Unit tests for the MotoGuard logic. Build and run with:
//   g++ -std=c++17 -I../core test_core.cpp -o test_core && ./test_core
#include <stdio.h>
#include <string>
#include <vector>

#include "motoguard_core.h"

using namespace motoguard;

struct FakeHardware : IHardware {
  int closeCount = 0, openCount = 0, smsCount = 0, beepCount = 0;
  bool buzzerOn = false;
  std::string led = "off";
  std::vector<EventType> events;
  std::string lastSms;
  bool hasPosition = true;
  float lat = 7.18570f, lon = 1.99120f;

  void ignitionClose() override { closeCount++; }
  void ignitionOpen() override { openCount++; }
  void ledGreen() override { led = "green"; }
  void ledRed() override { led = "red"; }
  void ledOff() override { led = "off"; }
  void buzzer(bool on) override { buzzerOn = on; }
  void beep(uint16_t) override { beepCount++; }
  void sendSms(const char* text) override { smsCount++; lastSms = text; }
  void sendEvent(EventType type, const char*) override { events.push_back(type); }
  bool getPosition(float* a, float* b) override {
    if (!hasPosition) return false;
    *a = lat;
    *b = lon;
    return true;
  }
  int count(EventType type) const {
    int n = 0;
    for (EventType e : events) if (e == type) n++;
    return n;
  }
};

static int failed = 0;
#define CHECK(cond)                                                    \
  do {                                                                 \
    if (!(cond)) {                                                     \
      printf("  FAIL line %d: %s\n", __LINE__, #cond);                 \
      failed++;                                                        \
    }                                                                  \
  } while (0)

static void testNormalStart() {
  printf("scenario 1: normal start\n");
  FakeHardware hw;
  Controller c(hw);
  c.setAuthorization(0, 0);
  c.onFingerprint(0, 100, 1000);
  CHECK(c.ignitionClosed());
  CHECK(hw.closeCount == 1);
  CHECK(hw.led == "green");
  CHECK(hw.count(EventType::AuthorizedStart) == 1);
  CHECK(hw.smsCount == 0);
}

static void testTheftAttempt() {
  printf("scenario 2: theft attempt\n");
  FakeHardware hw;
  Controller c(hw);
  c.setAuthorization(0, 0);
  c.onFingerprint(-1, 100, 1000);
  c.onFingerprint(-1, 100, 2000);
  CHECK(!c.alertActive());
  CHECK(hw.led == "red");
  c.onFingerprint(-1, 100, 3000);
  CHECK(c.alertActive());
  CHECK(hw.buzzerOn);
  CHECK(hw.smsCount == 1);
  CHECK(hw.lastSms.find("7.18570,1.99120") != std::string::npos);
  CHECK(hw.count(EventType::Locked) == 1);
  c.onFingerprint(-1, 100, 4000);  // more attempts do not send more alerts
  CHECK(hw.smsCount == 1);
  CHECK(!c.ignitionClosed());
  c.onFingerprint(0, 100, 5000);   // the owner unlocks everything
  CHECK(!c.alertActive());
  CHECK(!hw.buzzerOn);
  CHECK(c.ignitionClosed());
  CHECK(c.failures() == 0);
}

static void testSmsWithoutPosition() {
  printf("alert without a GPS fix\n");
  FakeHardware hw;
  hw.hasPosition = false;
  Controller c(hw);
  for (int i = 0; i < 3; i++) c.onFingerprint(-1, 0, 1000 * i);
  CHECK(hw.smsCount == 1);
  CHECK(hw.lastSms.find("Position unavailable") != std::string::npos);
}

static void testGuestExpiry() {
  printf("scenario 4: guest access expires\n");
  FakeHardware hw;
  Controller c(hw);
  c.setAuthorization(1, 1000);
  c.onFingerprint(1, 999, 0);
  CHECK(c.ignitionClosed());
  Controller d(hw);
  d.setAuthorization(1, 1000);
  d.onFingerprint(1, 1000, 0);
  CHECK(!d.ignitionClosed());
  Controller e(hw);
  e.setAuthorization(1, 1000);
  e.clearAuthorization(1);
  e.onFingerprint(1, 10, 0);
  CHECK(!e.ignitionClosed());
}

static void testRescue() {
  printf("scenario 5: rescue code\n");
  FakeHardware hw;
  Controller c(hw);
  c.onRescueCode(true, 0);
  CHECK(c.ignitionClosed());
  CHECK(hw.count(EventType::RescueUsed) == 1);
  FakeHardware hw2;
  Controller d(hw2);
  d.onRescueCode(false, 0);
  d.onRescueCode(false, 0);
  CHECK(!d.alertActive());
  d.onRescueCode(false, 0);
  CHECK(d.alertActive());
  CHECK(hw2.smsCount == 1);
}

static void testNeverCutRunningEngine() {
  printf("risk R11: never cut a running engine\n");
  FakeHardware hw;
  Controller c(hw);
  c.setAuthorization(0, 0);
  c.onFingerprint(0, 0, 0);
  c.onEngineRunning(true, 1000);
  for (int i = 0; i < 3; i++) c.onFingerprint(-1, 0, 2000 + i);
  CHECK(c.alertActive());
  CHECK(hw.openCount == 0);
  CHECK(c.ignitionClosed());
  c.tick(10000000);  // a long time later, still running
  CHECK(hw.openCount == 0);
}

static void testRearm() {
  printf("re-arming after the engine stops\n");
  FakeHardware hw;
  Controller c(hw);
  c.setAuthorization(0, 0);
  c.onFingerprint(0, 0, 0);
  c.tick(59999);
  CHECK(c.ignitionClosed());
  c.tick(60000);
  CHECK(!c.ignitionClosed());
  CHECK(hw.openCount == 1);
  CHECK(hw.count(EventType::Rearmed) == 1);
  // with a running engine, the delay starts when the engine stops
  FakeHardware hw2;
  Controller d(hw2);
  d.setAuthorization(0, 0);
  d.onFingerprint(0, 0, 0);
  d.onEngineRunning(true, 1000);
  d.tick(500000);
  CHECK(d.ignitionClosed());
  d.onEngineRunning(false, 500000);
  d.tick(559999);
  CHECK(d.ignitionClosed());
  d.tick(560000);
  CHECK(!d.ignitionClosed());
}

static void testMotion() {
  printf("scenario 6: motion while parked\n");
  FakeHardware hw;
  Controller c(hw);
  // a short shake does nothing
  c.onMotion(0.4f, 0);
  c.onMotion(0.4f, 2000);
  c.onMotion(0.0f, 2500);
  CHECK(hw.beepCount == 0 && !c.alertActive());
  // continuous motion
  c.onMotion(0.4f, 10000);
  c.onMotion(0.4f, 14999);
  CHECK(hw.beepCount == 0);
  c.onMotion(0.4f, 15000);
  CHECK(hw.beepCount == 1);
  CHECK(!c.alertActive());
  c.onMotion(0.4f, 24999);
  CHECK(!c.alertActive());
  c.onMotion(0.4f, 25000);
  CHECK(c.alertActive());
  CHECK(hw.smsCount == 1);
  c.onMotion(0.4f, 30000);
  CHECK(hw.smsCount == 1);
  // motion is ignored while the owner rides
  FakeHardware hw2;
  Controller d(hw2);
  d.setAuthorization(0, 0);
  d.onFingerprint(0, 0, 0);
  d.onMotion(0.5f, 1000);
  d.onMotion(0.5f, 40000);
  CHECK(!d.alertActive());
}

static void testPosition() {
  printf("parked position change\n");
  FakeHardware hw;
  Controller c(hw);
  c.onPosition(7.18570f, 1.99120f);
  c.onPosition(7.18580f, 1.99120f);  // about 11 m
  CHECK(!c.alertActive());
  c.onPosition(7.18670f, 1.99120f);  // about 110 m
  CHECK(c.alertActive());
  CHECK(hw.smsCount == 1);
  float d = distanceMeters(7.0f, 2.0f, 7.001f, 2.0f);
  CHECK(d > 110.0f && d < 111.0f);
}

static void testPowerLost() {
  printf("risk R2: main power lost\n");
  FakeHardware hw;
  Controller c(hw);
  c.onMainPower(true);
  c.onMainPower(false);
  c.onMainPower(false);
  CHECK(hw.smsCount == 1);
  CHECK(hw.count(EventType::PowerLost) == 1);
  c.onMainPower(true);
  c.onMainPower(false);
  CHECK(hw.smsCount == 2);
}

int main() {
  testNormalStart();
  testTheftAttempt();
  testSmsWithoutPosition();
  testGuestExpiry();
  testRescue();
  testNeverCutRunningEngine();
  testRearm();
  testMotion();
  testPosition();
  testPowerLost();
  if (failed == 0) {
    printf("\nAll tests passed.\n");
    return 0;
  }
  printf("\n%d check(s) failed.\n", failed);
  return 1;
}
