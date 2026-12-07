#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <deque>
#include <iostream>
#include <iterator>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 kGearMin = 1;
constexpr i64 kGearMax = 8;
constexpr i64 kTopMin = 100;
constexpr i64 kTopMax = 400;
constexpr i64 kAccMin = 1;
constexpr i64 kAccMax = 100;
constexpr i64 kGripMin = 1;
constexpr i64 kGripMax = 100;
constexpr i64 kLapsMin = 1;
constexpr i64 kLapsMax = 20;
constexpr i64 kTrackMin = 100;
constexpr i64 kTrackMax = 5000;
constexpr i64 kIdMax = 12;

enum class Status { Ok, BadArg, NotFound, Empty };
enum class ErrCode { BadSyntax, BadArg, BadGear, DupId, NotFound, RaceOver, NoHistory, Empty };

const char *errText(ErrCode code);
std::vector<std::string> errLine(ErrCode code);

std::vector<std::string> tokenize(const std::string &line);
bool isValidId(const std::string &text);
bool decodeInt(const std::string &text, i64 &out);
bool decodeBounded(const std::string &text, i64 lo, i64 hi, i64 &out);
bool splitCsv(const std::string &text, std::vector<std::string> &out);

struct Car {
    std::string id;
    i64 top = 0;
    i64 accel = 0;
    i64 grip = 0;
};

struct Entrant {
    std::string id;
    i64 top = 0;
    i64 accel = 0;
    i64 grip = 0;
    i64 gear = 1;
    i64 speed = 0;
    i64 dist = 0;
    i64 laps = 0;
    i64 tick = 0;
    bool finished = false;
};

struct Race {
    std::string id;
    i64 laps = 1;
    i64 track = 100;
    i64 tick = 0;
    std::vector<std::string> order;
    std::unordered_map<std::string, Entrant> entrants;
};

struct Advance {
    i64 speed = 0;
    i64 dist = 0;
    i64 gear = 1;
};

i64 gearCap(i64 top, i64 gear);
Car buildCar(const std::string &id, i64 top, i64 accel, i64 grip);
Entrant buildEntrant(const Car &car);
i64 effectiveCap(const Entrant &car, i64 gear);
Advance advance(const Entrant &car, i64 gear);
i64 lapsFor(i64 dist, i64 track);

class Registry {
public:
    bool addCar(const Car &car);
    const Car *getCar(const std::string &id) const;
    bool hasCar(const std::string &id) const;
    bool addRace(const Race &race);
    Race *getRace(const std::string &id);
    const Race *getRace(const std::string &id) const;
    Entrant *entrant(Race &race, const std::string &id);
    std::size_t carCount() const;
    std::vector<Car> allCars() const;

private:
    std::unordered_map<std::string, Car> cars_;
    std::unordered_map<std::string, Race> races_;
};

struct JournalEntry {
    std::string race;
    std::string car;
    i64 tick = 0;
    std::unordered_map<std::string, Entrant> entrants;
};

class Journal {
public:
    void record(const std::string &raceId, const std::string &carId, i64 tick,
                const std::unordered_map<std::string, Entrant> &entrants);
    bool rewind(const std::string &raceId, JournalEntry &out);
    std::size_t depth() const;

private:
    std::deque<JournalEntry> entries_;
};

std::vector<Car> filterCars(const std::vector<Car> &cars, i64 minTop, i64 minGrip);
std::vector<std::string> renderFilter(const std::vector<Car> &cars, i64 minTop, i64 minGrip);
std::vector<Entrant> standings(const Race &race);
std::vector<std::string> renderBoard(const Race *race, i64 limit);

i64 meanOf(const std::vector<i64> &values);
i64 upperMedian(const std::vector<i64> &values);
std::vector<i64> numericValues(const Race &race);
std::vector<std::string> renderStats(const Race *race);

std::vector<std::string> opRegister(Registry &reg, const std::vector<std::string> &tokens);
std::vector<std::string> opRace(Registry &reg, const std::vector<std::string> &tokens);
std::vector<std::string> opShift(Registry &reg, Journal &jrn, const std::vector<std::string> &tokens);
std::vector<std::string> opRollback(Registry &reg, Journal &jrn, const std::vector<std::string> &tokens);
std::vector<std::string> handleFilter(Registry &reg, const std::vector<std::string> &tokens);
std::vector<std::string> handleBoard(Registry &reg, const std::vector<std::string> &tokens);
std::vector<std::string> handleStats(Registry &reg, const std::vector<std::string> &tokens);
std::vector<std::string> dispatch(Registry &reg, Journal &jrn, const std::vector<std::string> &tokens);
int run(std::istream &in, std::ostream &out);

}  // namespace engine
