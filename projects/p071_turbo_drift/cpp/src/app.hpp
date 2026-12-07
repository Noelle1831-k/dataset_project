#ifndef TURBO_DRIFT_APP_HPP
#define TURBO_DRIFT_APP_HPP

#include <cstdio>
#include <string>
#include <vector>

struct Car {
    std::string id;
    int power;
    int grip;
    int best;
    int runs;
};

struct Event {
    int seq;
    std::string car;
    int speed;
    int angle;
    int ticks;
    int gain;
    int end;
};

struct Snapshot {
    int pos;
    int score;
    int combo;
    int tire;
    int seq;
    int eventCount;
    std::string carId;
    int best;
    int runs;
};

struct Store {
    bool ready;
    int track;
    int grip;
    int pos;
    int score;
    int combo;
    int tire;
    int seq;
    std::string active;
    std::vector<Car> cars;
    std::vector<Event> events;
    std::vector<Snapshot> history;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseIntStrict(const std::string &token, int &value);
bool validId(const std::string &token);
bool inRange(int value, int low, int high);

void initStore(Store &store);
void resetStore(Store &store, int track, int grip);
Car *findCar(Store &store, const std::string &id);
const Car *findCar(const Store &store, const std::string &id);
std::vector<Car> orderedCars(const Store &store);
bool addCar(Store &store, const std::string &id, int power, int grip, bool &created);
int removeCar(Store &store, const std::string &id);
Snapshot makeSnapshot(const Store &store, const Car &car);
void pushSnapshot(Store &store, const Snapshot &snapshot);
void restoreSnapshot(Store &store, const Snapshot &snapshot);

std::string cmdInit(const std::vector<std::string> &tokens, Store &store);
std::string cmdCar(const std::vector<std::string> &tokens, Store &store);
std::string cmdSelect(const std::vector<std::string> &tokens, Store &store);
std::string cmdDrift(const std::vector<std::string> &tokens, Store &store);

void recordDrift(Store &store, const Car &car);
int undoDepth(const Store &store);
std::string cmdUndo(const std::vector<std::string> &tokens, Store &store);

std::vector<std::string> cmdQuery(const std::vector<std::string> &tokens, Store &store);

bool comesFirst(const Car &left, const Car &right);
std::vector<Car> rankedCars(const Store &store);
std::vector<std::string> topLines(const Store &store, int limit);

std::vector<std::string> cmdStats(const std::vector<std::string> &tokens, Store &store);

#endif
