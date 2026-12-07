#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::hasCar(const string &ident) const {
  return cars_.count(ident) > 0;
}

bool Registry::hasTrack(const string &ident) const {
  return tracks_.count(ident) > 0;
}

void Registry::addCar(const Car &car) {
  cars_[car.ident] = car;
  if (carLaps_.count(car.ident) == 0) {
    carLaps_[car.ident] = vector<size_t>();
  }
}

void Registry::addTrack(const Track &track) {
  tracks_[track.ident] = track;
  if (trackLaps_.count(track.ident) == 0) {
    trackLaps_[track.ident] = vector<size_t>();
  }
}

void Registry::addLap(const Lap &lap) {
  laps_.push_back(lap);
  carLaps_[lap.car].push_back(laps_.size() - 1);
  trackLaps_[lap.track].push_back(laps_.size() - 1);
}

const Car *Registry::findCar(const string &ident) const {
  auto slot = cars_.find(ident);
  if (slot == cars_.end()) {
    return nullptr;
  }
  return &slot->second;
}

const Track *Registry::findTrack(const string &ident) const {
  auto slot = tracks_.find(ident);
  if (slot == tracks_.end()) {
    return nullptr;
  }
  return &slot->second;
}

vector<Lap> Registry::lapsOfCar(const string &ident) const {
  vector<Lap> out;
  auto slot = carLaps_.find(ident);
  if (slot == carLaps_.end()) {
    return out;
  }
  for (size_t index : slot->second) {
    out.push_back(laps_[index]);
  }
  return out;
}

vector<Lap> Registry::lapsOnTrack(const string &ident) const {
  vector<Lap> out;
  auto slot = trackLaps_.find(ident);
  if (slot == trackLaps_.end()) {
    return out;
  }
  for (size_t index : slot->second) {
    out.push_back(laps_[index]);
  }
  return out;
}

vector<Lap> Registry::allLaps() const {
  return laps_;
}

Counts Registry::counts() const {
  Counts result;
  result.cars = static_cast<i64>(cars_.size());
  result.tracks = static_cast<i64>(tracks_.size());
  result.laps = static_cast<i64>(laps_.size());
  for (const Lap &lap : laps_) {
    if (lap.clean == 1) {
      result.clean += 1;
    }
  }
  return result;
}

Snapshot Registry::state() const {
  Snapshot snap;
  snap.cars = cars_;
  snap.tracks = tracks_;
  snap.laps = laps_;
  return snap;
}

void Registry::restore(const Snapshot &snap) {
  cars_ = snap.cars;
  tracks_ = snap.tracks;
  laps_ = snap.laps;
  carLaps_.clear();
  trackLaps_.clear();
  for (const auto &pair : cars_) {
    carLaps_[pair.first] = vector<size_t>();
  }
  for (const auto &pair : tracks_) {
    trackLaps_[pair.first] = vector<size_t>();
  }
  for (size_t index = 0; index < laps_.size(); ++index) {
    carLaps_[laps_[index].car].push_back(index);
    trackLaps_[laps_[index].track].push_back(index);
  }
}
