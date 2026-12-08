#include "common.hpp"

using namespace std;
using namespace engine;

const map<string, TrackProfile> engine::kTracks = {
    {"COAST", {150, 240, 30, 60, 100}}, {"CANYON", {170, 280, 35, 65, 112}},
    {"HARBOR", {120, 200, 25, 50, 95}}, {"ALPINE", {140, 230, 40, 70, 108}},
    {"NEON", {200, 320, 30, 55, 120}},
};

const map<string, i64> engine::kCarBps = {{"RWD", 125}, {"AWD", 110}, {"FWD", 100}};

bool engine::is_class(const string &name) {
  return kCarBps.find(name) != kCarBps.end();
}

bool engine::is_track(const string &name) {
  return kTracks.find(name) != kTracks.end();
}

TrackProfile engine::track_profile(const string &code) {
  const auto found = kTracks.find(code);
  if (found == kTracks.end()) {
    throw LexError(Status::BadArg);
  }
  return found->second;
}

i64 engine::clamp_value(i64 value, i64 lo, i64 hi) {
  if (value < lo) {
    return lo;
  }
  if (value > hi) {
    return hi;
  }
  return value;
}

DriftDriver engine::create_driver(const string &id, const string &car_class, i64 grip, i64 power) {
  if (!is_class(car_class)) {
    throw LexError(Status::BadArg);
  }
  if (grip < 0 || grip > 1000 || power < 0 || power > 1000) {
    throw LexError(Status::Range);
  }
  DriftDriver driver;
  driver.id = id;
  driver.car_class = car_class;
  driver.grip = grip;
  driver.power = power;
  return driver;
}

string engine::tier_for(i64 total) {
  if (total >= 10000000) {
    return "ELITE";
  }
  if (total >= 1000000) {
    return "PRO";
  }
  return "ROOKIE";
}

i64 engine::control_value(const DriftDriver &driver, const TrackProfile &profile, i64 angle, i64 taps) {
  i64 control = 1000;
  if (angle < profile.lo_angle) {
    control -= (profile.lo_angle - angle) * 25;
  } else if (angle > profile.hi_angle) {
    control -= (angle - profile.hi_angle) * 25;
  }
  control -= std::abs(taps - 3) * 60;
  control -= std::max<i64>(0, 400 - driver.grip) * 2;
  control -= std::max<i64>(0, 350 - driver.power) * 2;
  return clamp_value(control, 0, 1000);
}

RunResult engine::score_run(const DriftDriver &driver, const Session &session, i64 sector,
                            i64 speed, i64 angle, i64 taps) {
  const TrackProfile profile = track_profile(session.track);
  const i64 control = control_value(driver, profile, angle, taps);
  const bool in_band = speed >= profile.lo_speed && speed <= profile.hi_speed;
  i64 bonus = 30;
  if (!in_band) {
    const i64 dist = speed < profile.lo_speed ? profile.lo_speed - speed : speed - profile.hi_speed;
    bonus = std::max<i64>(-80, -((dist * 3) / 2));
  }
  const i64 speed_multiplier = 100 + bonus;
  i64 score = (speed * (200 + control) * speed_multiplier) / 100;
  score = (score * profile.multiplier) / 100;
  score = (score * (100 + (sector - 1) * 15)) / 100;
  score = (score * kCarBps.at(driver.car_class)) / 100;
  score = (score * (600 + driver.grip)) / 1000;
  score = (score * (600 + driver.power)) / 1000;
  score = (score * (800 + session.surface_grip)) / 1000;
  const bool spin = (driver.grip < 250 && speed > 200) || taps > 7 || angle > 80 || angle < 10;
  if (spin) {
    return {score / 2, "SPIN", true};
  }
  if (control >= 900 && in_band && taps == 3) {
    return {(score * 125) / 100, "PERFECT", false};
  }
  if (control >= 700) {
    return {(score * 110) / 100, "CLEAN", false};
  }
  return {score, "MESSY", false};
}
