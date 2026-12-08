#ifndef RACING_COMMON_HPP
#define RACING_COMMON_HPP

#include <algorithm>
#include <cstddef>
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
constexpr int MAX_CARS = 128;

enum class Status {
    Ok = 0,
    Syntax,
    BadArg,
    NotFound,
    Empty,
    Complete,
    Duplicate,
    NoHistory,
    StateError,
    Unknown
};

enum class DriveMode { Pace, Attack, Conserve };
enum class CarStatus { Active, Finished };

struct RaceConfig {
    i64 track = 1200;
    i64 laps = 3;
    i64 surface = 80;
    i64 totalDistance() const { return track * laps; }
};

struct Car {
    std::string cid;
    std::string team;
    i64 speed = 0;
    i64 grip = 0;
    i64 boost = 0;
    DriveMode mode = DriveMode::Pace;
    i64 aggression = 0;
    i64 dist = 0;
    i64 lap = 0;
    i64 energy = 100;
    i64 score = 0;
    CarStatus status = CarStatus::Active;
    i64 finishPos = 0;
};

struct RaceState {
    RaceConfig config;
    std::vector<Car> cars;
    i64 tick = 0;
    std::vector<std::string> finishOrder;
};

struct LexLine {
    std::string command;
    std::vector<std::pair<std::string, std::string>> pairs;
};

const char *statusCode(Status status);
Status lexParse(const std::string &raw, LexLine &line);
Status lexCheckKeys(const LexLine &line, const std::vector<std::string> &allowed);
bool lexHas(const LexLine &line, const std::string &key);
Status lexGetName(const LexLine &line, const std::string &key, bool required, std::string &out);
Status lexGetInt(const LexLine &line, const std::string &key, i64 low, i64 high, bool required, i64 &out);
Status lexGetChoice(const LexLine &line, const std::string &key,
                    const std::vector<std::string> &choices, bool required, std::string &out);

const char *domModeName(DriveMode mode);
i64 domModeCost(DriveMode mode);
i64 domModeMultiplier(DriveMode mode);
bool domValid(const Car &car);
Car domMakeCar(const std::string &cid, const std::string &team, i64 speed, i64 grip,
               i64 boost, DriveMode mode, i64 aggression);
i64 domTickDelta(const Car &car, const RaceConfig &config);
i64 domObstacleLoss(const Car &car);
i64 domFinishBonus(i64 position);

class Registry {
public:
    explicit Registry(RaceState &state) : state_(&state) {}
    Car *find(const std::string &cid);
    bool has(const std::string &cid);
    Status add(const Car &car);
    std::size_t count() const;
    std::size_t activeCount() const;
    std::size_t finishedCount() const;
    i64 totalScore() const;
    std::size_t teamCount(const std::string &team) const;

private:
    RaceState *state_;
};

Status opsApplyStrategy(Car &car, DriveMode mode, i64 aggression);
void opsRunSteps(RaceState &state, i64 count, std::ostream &out);

class Journal {
public:
    explicit Journal(std::size_t limit = 50) : limit_(limit) {}
    void push(const RaceState &state);
    Status undo(int steps, RaceState &out);
    void clear();
    std::size_t depth() const;
    void popBack();

private:
    std::size_t limit_;
    std::vector<RaceState> snapshots_;
};

std::vector<const Car *> srchSelect(const RaceState &state, const std::string *team, i64 minScore);
std::vector<const Car *> srchRank(const RaceState &state, const std::string *team, i64 minScore,
                                  const std::string &sortMode, std::size_t top);
i64 srchDistanceSpan(const std::vector<const Car *> &cars);

struct Summary {
    i64 count = 0;
    i64 meanScore = 0;
    i64 medianScore = 0;
    i64 p90Score = 0;
    i64 meanDistance = 0;
};

Summary metEvaluate(const std::vector<const Car *> &cars);
std::string metCarLine(const Car &car);
std::string metRankLine(i64 rank, const Car &car);
std::string metMetricLine(const Summary &summary);

}  // namespace engine

#endif
