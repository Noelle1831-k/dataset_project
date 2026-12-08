#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {
namespace domain {
namespace {
bool asciiAlnum(char ch) {
  return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
         (ch >= '0' && ch <= '9');
}

i64 trackMultiplier(const string& track) {
  if (track == "COAST") return 100;
  if (track == "HARBOR") return 110;
  if (track == "CANYON") return 125;
  if (track == "NIGHT") return 90;
  return 0;
}
}  // namespace

bool normalizeCar(const string& value, string& output) {
  if (value.empty() || value.size() > 12) return false;
  for (char ch : value) {
    if (!asciiAlnum(ch) && ch != '_') return false;
  }
  output = lexer::upper(value);
  return true;
}

bool normalizeTrack(const string& value, string& output) {
  output = lexer::upper(value);
  return trackMultiplier(output) != 0;
}

Driver buildDriver(const string& ident, const string& car,
                   i64 grip, i64 power, i64 style) {
  Driver driver;
  driver.ident = lexer::upper(ident);
  for (char& ch : driver.ident) {
    if (ch >= 'A' && ch <= 'Z') ch = static_cast<char>(ch - 'A' + 'a');
  }
  driver.car = car;
  driver.grip = grip;
  driver.power = power;
  driver.style = style;
  return driver;
}

i64 scoreRun(const Driver& driver, const string& track,
             i64 entry, i64 angle, i64 combo, i64 clean) {
  i64 pressure = driver.grip + driver.power;
  i64 raw = (entry * angle * (100 + pressure)) / 1000;
  i64 multiplier = trackMultiplier(track);
  i64 technique = combo * (10 + driver.style);
  i64 control = clean == 1 ? entry : 0;
  return (raw * multiplier) / 100 + technique + control;
}

void applyRun(Driver& driver, i64 points) {
  driver.runs += 1;
  driver.total += points;
  if (points > driver.best) driver.best = points;
}
}  // namespace domain
}  // namespace engine
