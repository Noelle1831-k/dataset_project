#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace drift {

const int MAX_CARS = 64;
const int MAX_RUNS = 512;

enum ActionKind {
    ACT_ADD = 1,
    ACT_TUNE = 2,
    ACT_DELETE = 3,
    ACT_RUN = 4,
};

struct Car {
    std::string id;
    int power;
    int grip;
    int weight;
};

struct Run {
    std::string runId;
    std::string carId;
    long long score;
};

struct Action {
    int kind;
    std::string id;
    std::string runId;
    Car oldCar;
    std::vector<Run> removed;
};

struct QueryRow {
    std::string id;
    long long best;
    int count;
};

struct Session {
    int trackGrip;
    int difficulty;
    bool initialized;
    std::unordered_map<std::string, Car> cars;
    std::vector<Run> runs;
    std::vector<Action> history;
};

std::vector<std::string> splitLine(const std::string &line);
bool parseInteger(const std::string &token, int &out);
bool parseBounded(const std::string &token, int low, int high, int &out);
bool validId(const std::string &token);

Session newSession(int trackGrip, int difficulty);
Car *getCar(Session &session, const std::string &carId);
void putCar(Session &session, const Car &car);
bool removeCar(Session &session, const std::string &carId, Car &removedCar, std::vector<Run> &removedRuns);
void restoreCar(Session &session, const Car &car, const std::vector<Run> &runs);
Run *findRun(Session &session, const std::string &runId);
bool addRun(Session &session, const Run &run);
bool removeRun(Session &session, const std::string &runId);

long long scoreAngles(const Car &car, const std::vector<int> &angles, int trackGrip, int difficulty);
std::string addCar(Session &session, const std::string &carId, int power, int grip, int weight);
std::string tuneCar(Session &session, const std::string &carId, int power, int grip, int weight);
std::string deleteCar(Session &session, const std::string &carId);
std::string runDrift(Session &session, const std::string &runId, const std::string &carId, const std::vector<int> &angles);

void recordAdd(Session &session, const std::string &carId);
void recordTune(Session &session, const std::string &carId, const Car &oldCar);
void recordDelete(Session &session, const std::string &carId, const Car &car, const std::vector<Run> &runs);
void recordRun(Session &session, const std::string &runId);
void clearHistory(Session &session);
int undo(Session &session, int steps);

std::pair<long long, int> carSummary(const Session &session, const std::string &carId);
std::vector<QueryRow> collectRows(const Session &session, long long minScore);
std::pair<std::string, long long> sessionLeader(const Session &session);

std::vector<QueryRow> rankRows(const Session &session, long long minScore);
std::vector<std::string> topLines(const Session &session, int limit, long long minScore);

std::string statsLine(const Session &session);

}  // namespace drift

#endif
