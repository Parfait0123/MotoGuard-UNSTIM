// MotoGuard UNSTIM - hardware independent logic.
// This file has no dependency on Arduino, so it can be compiled and tested on a
// computer without any board. The firmware and the Wokwi simulation both use it.
#pragma once

#include <math.h>
#include <stdint.h>
#include <stdio.h>

namespace motoguard {

enum class EventType {
  AuthorizedStart,
  AuthFailure,
  Locked,
  RescueUsed,
  SuspiciousMotion,
  PowerLost,
  Rearmed
};

inline const char* eventName(EventType type) {
  switch (type) {
    case EventType::AuthorizedStart: return "AUTHORIZED_START";
    case EventType::AuthFailure: return "AUTH_FAILURE";
    case EventType::Locked: return "LOCKED";
    case EventType::RescueUsed: return "RESCUE_USED";
    case EventType::SuspiciousMotion: return "SUSPICIOUS_MOTION";
    case EventType::PowerLost: return "POWER_LOST";
    case EventType::Rearmed: return "REARMED";
  }
  return "UNKNOWN";
}

// Everything the logic needs from the outside world.
class IHardware {
 public:
  virtual ~IHardware() {}
  virtual void ignitionClose() = 0;
  virtual void ignitionOpen() = 0;
  virtual void ledGreen() = 0;
  virtual void ledRed() = 0;
  virtual void ledOff() = 0;
  virtual void buzzer(bool on) = 0;
  virtual void beep(uint16_t durationMs) = 0;
  virtual void sendSms(const char* text) = 0;
  virtual void sendEvent(EventType type, const char* detail) = 0;
  virtual bool getPosition(float* lat, float* lon) = 0;
};

struct Config {
  uint8_t maxAttempts = 3;            // failed fingerprints before the alert
  uint8_t maxRescueAttempts = 3;      // wrong rescue codes before the alert
  uint32_t rearmDelayMs = 60000;      // engine off for this long, the ignition is cut again
  uint32_t preAlarmMs = 5000;         // continuous motion before the short pre-alarm
  uint32_t criticalMs = 15000;        // continuous motion before the critical alert
  float motionThresholdG = 0.15f;     // deviation from 1 g that counts as motion
  float moveDistanceM = 50.0f;        // parked position change that raises an alert
};

// One entry per fingerprint template stored in the sensor.
struct Authorization {
  bool used = false;
  uint32_t endEpoch = 0;  // 0 means permanent
  bool isValid(uint32_t nowEpoch) const {
    return used && (endEpoch == 0 || nowEpoch < endEpoch);
  }
};

// Distance in metres between two close points (equirectangular approximation).
inline float distanceMeters(float lat1, float lon1, float lat2, float lon2) {
  const float kPi = 3.14159265f;
  float dy = (lat2 - lat1) * 110540.0f;
  float dx = (lon2 - lon1) * 111320.0f * cosf(lat1 * kPi / 180.0f);
  return sqrtf(dx * dx + dy * dy);
}

class Controller {
 public:
  static const int kSlots = 16;

  explicit Controller(IHardware& hw, const Config& cfg = Config()) : hw_(hw), cfg_(cfg) {}

  void setAuthorization(int slot, uint32_t endEpoch) {
    if (slot < 0 || slot >= kSlots) return;
    auth_[slot].used = true;
    auth_[slot].endEpoch = endEpoch;
  }

  void clearAuthorization(int slot) {
    if (slot < 0 || slot >= kSlots) return;
    auth_[slot].used = false;
  }

  // slot is the matched template, or -1 when the finger matched nothing.
  void onFingerprint(int slot, uint32_t nowEpoch, uint32_t nowMs) {
    bool ok = slot >= 0 && slot < kSlots && auth_[slot].isValid(nowEpoch);
    if (ok) {
      grant(EventType::AuthorizedStart, "fingerprint", nowMs);
      return;
    }
    failures_++;
    hw_.ledRed();
    hw_.sendEvent(EventType::AuthFailure, slot >= 0 ? "expired or revoked" : "unknown finger");
    if (failures_ >= cfg_.maxAttempts && !alertActive_) {
      lockAndAlert(EventType::Locked, "ALERT: repeated failed fingerprint attempts.");
    }
  }

  // The rescue code is checked on the module, so it works without any network.
  void onRescueCode(bool valid, uint32_t nowMs) {
    if (valid) {
      grant(EventType::RescueUsed, "rescue code", nowMs);
      return;
    }
    rescueFailures_++;
    hw_.ledRed();
    if (rescueFailures_ >= cfg_.maxRescueAttempts && !alertActive_) {
      lockAndAlert(EventType::Locked, "ALERT: repeated wrong rescue codes.");
    }
  }

  // The engine state comes from the charging voltage of the motorcycle.
  void onEngineRunning(bool running, uint32_t nowMs) {
    engineRunning_ = running;
    if (!running) idleSince_ = nowMs;
  }

  // Called about once per second.
  void tick(uint32_t nowMs) {
    if (ignitionClosed_ && !engineRunning_ && (uint32_t)(nowMs - idleSince_) >= cfg_.rearmDelayMs) {
      hw_.ignitionOpen();
      ignitionClosed_ = false;
      hw_.ledOff();
      hw_.sendEvent(EventType::Rearmed, "engine off");
    }
  }

  // deviationG is the absolute difference between the measured acceleration and 1 g.
  void onMotion(float deviationG, uint32_t nowMs) {
    if (!isParked()) {
      moving_ = false;
      return;
    }
    if (deviationG < cfg_.motionThresholdG) {
      moving_ = false;
      return;
    }
    if (!moving_) {
      moving_ = true;
      motionStart_ = nowMs;
      preAlarmDone_ = false;
    }
    uint32_t duration = (uint32_t)(nowMs - motionStart_);
    if (!preAlarmDone_ && duration >= cfg_.preAlarmMs) {
      preAlarmDone_ = true;
      hw_.beep(300);
      hw_.sendEvent(EventType::SuspiciousMotion, "pre-alarm");
    }
    if (!alertActive_ && duration >= cfg_.criticalMs) {
      lockAndAlert(EventType::SuspiciousMotion, "ALERT: the motorcycle is moving while parked.");
    }
  }

  void onPosition(float lat, float lon) {
    if (!isParked() || !refSet_) {
      refLat_ = lat;
      refLon_ = lon;
      refSet_ = true;
      return;
    }
    if (!alertActive_ && distanceMeters(refLat_, refLon_, lat, lon) > cfg_.moveDistanceM) {
      lockAndAlert(EventType::SuspiciousMotion, "ALERT: the parked motorcycle changed position.");
    }
  }

  void onMainPower(bool present) {
    if (!present && powerOk_) {
      powerOk_ = false;
      hw_.sendSms("ALERT: main power lost, running on the backup battery.");
      hw_.sendEvent(EventType::PowerLost, "backup battery");
    } else if (present) {
      powerOk_ = true;
    }
  }

  bool ignitionClosed() const { return ignitionClosed_; }
  bool alertActive() const { return alertActive_; }
  uint8_t failures() const { return failures_; }

 private:
  bool isParked() const { return !ignitionClosed_ && !engineRunning_; }

  void grant(EventType type, const char* detail, uint32_t nowMs) {
    failures_ = 0;
    rescueFailures_ = 0;
    alertActive_ = false;
    hw_.buzzer(false);
    hw_.ignitionClose();
    ignitionClosed_ = true;
    idleSince_ = nowMs;  // if the engine is never started, the ignition is cut again
    hw_.ledGreen();
    hw_.sendEvent(type, detail);
  }

  // The ignition is never cut while the engine is running.
  void openIgnitionIfSafe() {
    if (engineRunning_) return;
    hw_.ignitionOpen();
    ignitionClosed_ = false;
  }

  void lockAndAlert(EventType type, const char* text) {
    alertActive_ = true;
    openIgnitionIfSafe();
    hw_.buzzer(true);
    char message[160];
    float lat = 0.0f, lon = 0.0f;
    if (hw_.getPosition(&lat, &lon)) {
      snprintf(message, sizeof(message), "%s Position %.5f,%.5f", text, lat, lon);
    } else {
      snprintf(message, sizeof(message), "%s Position unavailable", text);
    }
    hw_.sendSms(message);
    hw_.sendEvent(type, message);
  }

  IHardware& hw_;
  Config cfg_;
  Authorization auth_[kSlots];
  uint8_t failures_ = 0;
  uint8_t rescueFailures_ = 0;
  bool ignitionClosed_ = false;
  bool alertActive_ = false;
  bool engineRunning_ = false;
  bool powerOk_ = true;
  uint32_t idleSince_ = 0;
  bool moving_ = false;
  bool preAlarmDone_ = false;
  uint32_t motionStart_ = 0;
  bool refSet_ = false;
  float refLat_ = 0.0f;
  float refLon_ = 0.0f;
};

}  // namespace motoguard
