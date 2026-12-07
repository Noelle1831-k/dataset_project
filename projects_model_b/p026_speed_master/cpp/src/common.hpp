#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

inline constexpr i64 kPowerLow = 1;
inline constexpr i64 kPowerHigh = 2000;
inline constexpr i64 kGripLow = 0;
inline constexpr i64 kGripHigh = 10000;
inline constexpr i64 kLengthLow = 100;
inline constexpr i64 kLengthHigh = 100000;
inline constexpr i64 kCornersLow = 1;
inline constexpr i64 kCornersHigh = 200;
inline constexpr i64 kParLow = 1000;
inline constexpr i64 kParHigh = 600000;
inline constexpr i64 kTimeLow = 1000;
inline constexpr i64 kTimeHigh = 900000;
inline constexpr i64 kBoostLow = 0;
inline constexpr i64 kBoostHigh = 10;
inline constexpr i64 kKLow = 1;
inline constexpr i64 kKHigh = 50;
inline constexpr i64 kStepsLow = 1;
inline constexpr i64 kStepsHigh = 100;

struct ProtocolError {
  std::string code;
};

struct Car {
  std::string ident;
  std::string klass;
  i64 power = 0;
  i64 grip = 0;
};

struct Track {
  std::string ident;
  i64 length = 0;
  i64 corners = 0;
  i64 par = 0;
};

struct Lap {
  std::string car;
  std::string track;
  i64 time = 0;
  i64 boost = 0;
  i64 clean = 0;
};

struct Entry {
  std::string car;
  i64 best = 0;
  i64 laps = 0;
};

struct Counts {
  i64 cars = 0;
  i64 tracks = 0;
  i64 laps = 0;
  i64 clean = 0;
};

struct Snapshot {
  std::unordered_map<std::string, Car> cars;
  std::unordered_map<std::string, Track> tracks;
  std::vector<Lap> laps;
};

using PairMap = std::map<std::string, std::string>;

PairMap decodeLine(const std::string &line, std::string &command);
i64 parseNonNeg(const std::string &raw);
std::string parseIdentifier(const std::string &raw);
bool validIdentifier(const std::string &raw);
void requireKeys(const PairMap &pairs, const std::vector<std::string> &keys, std::vector<std::string> &out);
i64 bounded(i64 value, i64 low, i64 high);

std::string classifyClass(const std::string &raw);
Car makeCar(const std::string &ident, const std::string &klass, i64 power, i64 grip);
Track makeTrack(const std::string &ident, i64 length, i64 corners, i64 par);
Lap makeLap(const std::string &car, const std::string &track, i64 time, i64 boost, i64 clean);
const char *tierFor(i64 score);
i64 formScore(const Car &car, i64 cleanLaps, i64 boostTotal);

class Registry {
 public:
  bool hasCar(const std::string &ident) const;
  bool hasTrack(const std::string &ident) const;
  void addCar(const Car &car);
  void addTrack(const Track &track);
  void addLap(const Lap &lap);
  const Car *findCar(const std::string &ident) const;
  const Track *findTrack(const std::string &ident) const;
  std::vector<Lap> lapsOfCar(const std::string &ident) const;
  std::vector<Lap> lapsOnTrack(const std::string &ident) const;
  std::vector<Lap> allLaps() const;
  Counts counts() const;
  Snapshot state() const;
  void restore(const Snapshot &snap);

 private:
  std::unordered_map<std::string, Car> cars_;
  std::unordered_map<std::string, Track> tracks_;
  std::vector<Lap> laps_;
  std::unordered_map<std::string, std::vector<std::size_t>> carLaps_;
  std::unordered_map<std::string, std::vector<std::size_t>> trackLaps_;
};

class JournalLog {
 public:
  explicit JournalLog(std::size_t capacity = 2048);
  void capture(const Snapshot &state);
  std::size_t depth() const;
  Snapshot target(std::size_t steps) const;
  std::size_t rewind(std::size_t steps);

 private:
  std::deque<Snapshot> snapshots_;
  std::size_t capacity_;
};

class OperationEngine {
 public:
  OperationEngine(Registry &registry, JournalLog &journal);
  std::vector<std::string> handleRegister(const PairMap &pairs);
  std::vector<std::string> handleTrack(const PairMap &pairs);
  std::vector<std::string> handleLap(const PairMap &pairs);
  std::vector<std::string> handleForm(const PairMap &pairs);
  Registry &registry();
  JournalLog &journal();

 private:
  Registry &registry_;
  JournalLog &journal_;
};

std::vector<Entry> rankEntries(const Registry &registry, const std::string &trackId, i64 limit);
std::vector<std::string> formatRank(const Registry &registry, const std::string &trackId, const std::vector<Entry> &entries);
std::vector<Lap> scanWithin(const Registry &registry, const std::string &trackId, i64 ceiling);

struct Stats {
  i64 count = 0;
  i64 avg = 0;
  i64 median = 0;
  i64 p90 = 0;
  i64 best = 0;
};

Stats summarise(const std::vector<i64> &times);
std::vector<std::string> formatReport(const Registry &registry);
std::string formatForm(const std::string &carId, i64 score, const std::string &tier, i64 laps);

}  // namespace engine
