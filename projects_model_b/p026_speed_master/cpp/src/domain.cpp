#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool isIdentifier(const string &raw) {
  if (raw.empty() || raw.size() > 16) {
    return false;
  }
  for (char ch : raw) {
    bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
    bool digit = ch >= '0' && ch <= '9';
    if (!letter && !digit && ch != '_' && ch != '-') {
      return false;
    }
  }
  return true;
}

string normalise(const string &raw) {
  string low = raw;
  for (char &ch : low) {
    ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
  }
  return low;
}

}  // namespace

string engine::classifyClass(const string &raw) {
  const string low = normalise(raw);
  if (low != "gt" && low != "formula" && low != "rally") {
    throw ProtocolError{"BAD_ARG"};
  }
  return low;
}

Car engine::makeCar(const string &ident, const string &klass, i64 power, i64 grip) {
  Car car;
  car.ident = ident;
  car.klass = klass;
  car.power = power;
  car.grip = grip;
  return car;
}

Track engine::makeTrack(const string &ident, i64 length, i64 corners, i64 par) {
  Track track;
  track.ident = ident;
  track.length = length;
  track.corners = corners;
  track.par = par;
  return track;
}

Lap engine::makeLap(const string &car, const string &track, i64 time, i64 boost, i64 clean) {
  Lap lap;
  lap.car = car;
  lap.track = track;
  lap.time = time;
  lap.boost = boost;
  lap.clean = clean;
  return lap;
}

const char *engine::tierFor(i64 score) {
  if (score >= 20000) {
    return "S";
  }
  if (score >= 14000) {
    return "A";
  }
  if (score >= 7000) {
    return "B";
  }
  return "C";
}

i64 engine::formScore(const Car &car, i64 cleanLaps, i64 boostTotal) {
  const i64 base = car.power * 12 + car.grip / 50 + cleanLaps * 8;
  const i64 total = base - boostTotal * 3;
  if (total < 0) {
    return 0;
  }
  return total;
}

bool engine::validIdentifier(const string &raw) {
  return isIdentifier(raw);
}
