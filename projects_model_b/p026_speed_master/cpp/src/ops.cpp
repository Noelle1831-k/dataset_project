#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

Registry &OperationEngine::registry() {
  return registry_;
}

JournalLog &OperationEngine::journal() {
  return journal_;
}

vector<string> OperationEngine::handleRegister(const PairMap &pairs) {
  vector<string> values;
  requireKeys(pairs, {"car", "class", "power", "grip"}, values);
  const string ident = parseIdentifier(values[0]);
  const string klass = classifyClass(values[1]);
  const i64 power = bounded(parseNonNeg(values[2]), kPowerLow, kPowerHigh);
  const i64 grip = bounded(parseNonNeg(values[3]), kGripLow, kGripHigh);
  if (registry_.hasCar(ident)) {
    throw ProtocolError{"DUPLICATE"};
  }
  journal_.capture(registry_.state());
  registry_.addCar(makeCar(ident, klass, power, grip));
  return {"OK REGISTER car=" + ident + " class=" + klass};
}

vector<string> OperationEngine::handleTrack(const PairMap &pairs) {
  vector<string> values;
  requireKeys(pairs, {"track", "length", "corners", "par"}, values);
  const string ident = parseIdentifier(values[0]);
  const i64 length = bounded(parseNonNeg(values[1]), kLengthLow, kLengthHigh);
  const i64 corners = bounded(parseNonNeg(values[2]), kCornersLow, kCornersHigh);
  const i64 par = bounded(parseNonNeg(values[3]), kParLow, kParHigh);
  if (registry_.hasTrack(ident)) {
    throw ProtocolError{"DUPLICATE"};
  }
  journal_.capture(registry_.state());
  registry_.addTrack(makeTrack(ident, length, corners, par));
  return {"OK TRACK track=" + ident + " par=" + to_string(par)};
}

vector<string> OperationEngine::handleLap(const PairMap &pairs) {
  vector<string> values;
  requireKeys(pairs, {"car", "track", "time", "boost", "clean"}, values);
  const string carId = parseIdentifier(values[0]);
  const string trackId = parseIdentifier(values[1]);
  if (!registry_.hasCar(carId)) {
    throw ProtocolError{"NOT_FOUND"};
  }
  if (!registry_.hasTrack(trackId)) {
    throw ProtocolError{"NOT_FOUND"};
  }
  const i64 time = bounded(parseNonNeg(values[2]), kTimeLow, kTimeHigh);
  const i64 boost = bounded(parseNonNeg(values[3]), kBoostLow, kBoostHigh);
  const i64 clean = bounded(parseNonNeg(values[4]), 0, 1);
  i64 best = -1;
  for (const Lap &lap : registry_.lapsOfCar(carId)) {
    if (lap.track == trackId && (best < 0 || lap.time < best)) {
      best = lap.time;
    }
  }
  journal_.capture(registry_.state());
  registry_.addLap(makeLap(carId, trackId, time, boost, clean));
  vector<string> lines = {"OK LAP car=" + carId + " track=" + trackId + " time=" + to_string(time)};
  if (best >= 0 && time < best) {
    lines.push_back("PB car=" + carId + " track=" + trackId + " best=" + to_string(time));
  }
  return lines;
}

vector<string> OperationEngine::handleForm(const PairMap &pairs) {
  vector<string> values;
  requireKeys(pairs, {"car"}, values);
  const string carId = parseIdentifier(values[0]);
  const Car *car = registry_.findCar(carId);
  if (car == nullptr) {
    throw ProtocolError{"NOT_FOUND"};
  }
  const vector<Lap> laps = registry_.lapsOfCar(carId);
  i64 cleanLaps = 0;
  i64 boostTotal = 0;
  for (const Lap &lap : laps) {
    if (lap.clean == 1) {
      cleanLaps += 1;
    }
    boostTotal += lap.boost;
  }
  const i64 score = formScore(*car, cleanLaps, boostTotal);
  return {formatForm(carId, score, tierFor(score), static_cast<i64>(laps.size()))};
}
