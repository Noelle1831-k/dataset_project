#ifndef APP_HPP
#define APP_HPP

#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <utility>
#include <vector>

struct DashError {
    std::string code;
    explicit DashError(const std::string &value) : code(value) {}
};

struct Car {
    std::string id;
    int speed;
    int boost;
    int nos;
    int lane;
    int pos;
    std::string status;
    int traffic_hits;
    int ticks;
    Car();
};

struct Race {
    int length;
    int tick;
    std::vector<std::string> order;
    std::map<std::string, Car> cars;
    Race();
};

struct Snapshot {
    bool active;
    int length;
    int tick;
    std::vector<std::string> order;
    std::vector<Car> cars;
    Snapshot();
};

struct UndoEntry {
    std::string label;
    Snapshot state;
};

struct World {
    bool has_race;
    Race race;
    std::vector<UndoEntry> undo;
    World();
};

std::vector<std::string> tokenize(const std::string &line);
bool isIntToken(const std::string &token);
int parseRanged(const std::string &token, int lo, int hi);
void needArgs(const std::vector<std::string> &args, std::size_t count);

Car *findCar(Race &race, const std::string &id);
Car *lookupCar(Race &race, const std::string &id);
std::vector<Car *> allCars(Race &race);
std::vector<Car *> laneCars(Race &race, int lane);
void addCar(Race &race, const Car &car);
Race &requireRace(World &world);

bool validId(const std::string &token);
std::string cmdInit(World &world, const std::vector<std::string> &args);
std::string cmdAddCar(World &world, const std::vector<std::string> &args);
std::string cmdStep(World &world, const std::vector<std::string> &args);
std::string cmdTraffic(World &world, const std::vector<std::string> &args);
std::string cmdBoost(World &world, const std::vector<std::string> &args);

const std::size_t MAX_DEPTH = 256;
Snapshot snapshot(const World &world);
void restore(World &world, const Snapshot &snap);
void pushUndo(World &world, const std::string &label);
std::string undo(World &world);

std::vector<Car *> orderCars(const std::vector<Car *> &cars);
std::vector<std::pair<int, Car *> > rankRows(const std::vector<Car *> &cars);
Car *leader(const std::vector<Car *> &cars);

std::string cmdState(World &world, const std::vector<std::string> &args);
std::string cmdStandings(World &world, const std::vector<std::string> &args);

int countStatus(const std::vector<Car *> &cars, const std::string &status);
int sumPositions(const std::vector<Car *> &cars);
int fastestFinish(const std::vector<Car *> &cars);
std::string cmdStats(World &world, const std::vector<std::string> &args);

#endif
