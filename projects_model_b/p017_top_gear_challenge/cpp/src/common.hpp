#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;
using Fields = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Fault {
    std::string code;
    explicit Fault(const std::string &value) : code(value) {}
};

constexpr i64 kLapDistance = 1000;
constexpr std::size_t kSnapshotLimit = 512;

extern const char *const kStatusRunning;
extern const char *const kStatusFinished;
extern const char *const kStatusTimeout;
extern const char *const kStatusOutOfFuel;
extern const char *const kStatusWorn;
extern const std::vector<std::string> kModeNames;

struct ModeRule {
    i64 mult;
    i64 fuelNum;
    i64 wearDiv;
    i64 bonus;
    i64 lat;
};

struct Car {
    std::string cid;
    std::string name;
    i64 speed = 0;
    i64 grip = 0;
    i64 cap = 0;
    i64 dist = 0;
    i64 ticks = 0;
    i64 fuel = 0;
    i64 wear = 0;
    i64 bonus = 0;
    i64 moves = 0;
    std::string status;

    Car() = default;
    Car(std::string id, std::string label, i64 speed_in, i64 grip_in, i64 fuel_in);
    bool active() const;
};

struct Snapshot {
    std::string cid;
    i64 dist = 0;
    i64 ticks = 0;
    i64 fuel = 0;
    i64 wear = 0;
    i64 bonus = 0;
    i64 moves = 0;
    std::string status;
};

struct Session {
    std::string track;
    i64 laps = 0;
    i64 limit = 0;
    i64 moves = 0;
    i64 undos = 0;

    Session() = default;
    Session(std::string name, i64 laps_in, i64 limit_in);
    i64 targetDistance() const;
};

class Registry {
public:
    Registry();
    void reset(const std::string &track, i64 laps, i64 limit);
    bool hasSession() const;
    Session &session();
    const Session &session() const;
    void add(const Car &car);
    Car *find(const std::string &cid);
    const Car *find(const std::string &cid) const;
    i64 count() const;
    std::vector<Car> sortedCars() const;
    std::vector<Car> movedCars() const;
    i64 totalMoves() const;
    i64 countStatus(const std::string &status) const;

private:
    Session session_;
    bool active_session_ = false;
    std::vector<std::string> order_;
    std::map<std::string, Car> cars_;
};

class Journal {
public:
    void clear();
    void push(const Snapshot &snap);
    std::size_t size() const;
    bool takeBack(i64 count, std::vector<Snapshot> &out);

private:
    std::deque<Snapshot> entries_;
};

std::vector<std::string> tokenize(const std::string &line);
std::string commandOf(const std::vector<std::string> &tokens);
Fields fieldMap(const std::vector<std::string> &tokens);
void rejectUnknown(const Fields &fields, const std::vector<std::string> &allowed);
void requireKeys(const Fields &fields, const std::vector<std::string> &keys);
i64 decodeInt(const Fields &fields, const std::string &key, i64 low, i64 high);
i64 decodeIntOr(const Fields &fields, const std::string &key, i64 low, i64 high,
                i64 fallback);
std::string decodeWord(const Fields &fields, const std::string &key, std::size_t low,
                       std::size_t high);
std::string decodeWordOr(const Fields &fields, const std::string &key, std::size_t low,
                         std::size_t high, const std::string &fallback);
std::string decodeId(const Fields &fields, const std::string &key, std::size_t low,
                     std::size_t high);
std::string decodeChoice(const Fields &fields, const std::string &key,
                         const std::vector<std::string> &allowed,
                         const std::string &fallback);

Car buildCar(const std::string &cid, const std::string &name, i64 speed, i64 grip,
             i64 fuel);
Snapshot snapshotOf(const Car &car);
void restoreCar(Car &car, const Snapshot &snap);
ModeRule modeOf(const std::string &mode);
bool validCar(const Car &car);

i64 scoreOf(const Car &car, const Session &session);
i64 medianInt(const std::vector<i64> &values);
i64 percentileInt(const std::vector<i64> &values, i64 percent);
std::string carLine(const Car &car);
std::string rowLine(i64 position, const Car &car, i64 score);
std::vector<std::string> snapshotLines(const Registry &registry);

class Engine {
public:
    Registry registry;
    Journal journal;

    std::vector<std::string> init(const Fields &fields);
    std::vector<std::string> registerCar(const Fields &fields);
    std::vector<std::string> move(const Fields &fields);
    std::vector<std::string> undo(const Fields &fields);
    std::vector<std::string> score(const Fields &fields);
    std::vector<std::string> state(const Fields &fields);
};

std::vector<std::string> leaderboard(Engine &engine, const Fields &fields);

}  // namespace engine

#endif
