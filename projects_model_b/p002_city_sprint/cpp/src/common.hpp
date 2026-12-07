#ifndef CITY_SPRINT_COMMON_HPP
#define CITY_SPRINT_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <exception>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };
enum class Car { Viper, Phantom, Comet, Titan };
enum class RacerStatus { Ready, Raced, Penalty, Banned };
enum class Weather { Dry, Wet };
enum class Metric { Net, Best, Runs };

struct Racer {
    std::string id;
    Car car = Car::Viper;
    int pace = 0;
    int grip = 0;
    RacerStatus status = RacerStatus::Ready;
    i64 score = 0;
    i64 penalty = 0;
    i64 bestMs = -1;
    int runs = 0;
};

struct Command {
    std::string name;
    std::unordered_map<std::string, std::string> pairs;
};

struct FilterSpec {
    bool hasStatus = false;
    RacerStatus status = RacerStatus::Ready;
    bool hasCar = false;
    Car car = Car::Viper;
    bool hasMinNet = false;
    i64 minNet = 0;
};

struct LeaderRow {
    Racer racer;
    i64 value = 0;
};

struct SprintResult {
    i64 time = 0;
    i64 points = 0;
    Racer racer;
};

class ParseError : public std::exception {
public:
    explicit ParseError(std::string code) : code_(std::move(code)) {}
    const char *what() const noexcept override { return code_.c_str(); }
    const std::string &code() const { return code_; }
private:
    std::string code_;
};

class OperationError : public std::exception {
public:
    explicit OperationError(std::string code) : code_(std::move(code)) {}
    const char *what() const noexcept override { return code_.c_str(); }
    const std::string &code() const { return code_; }
private:
    std::string code_;
};

class Repository {
public:
    void add(const Racer &racer);
    Racer *get(const std::string &id);
    std::vector<Racer> all() const;
    int size() const;
    std::vector<Racer> snapshot() const;
    void restore(const std::vector<Racer> &snapshot);
    std::map<RacerStatus, int> statusCounts() const;
private:
    std::vector<Racer> items_;
};

class JournalLog {
public:
    void record(Repository &repository);
    bool undo(Repository &repository);
    int depth() const;
    void clear();
private:
    std::vector<std::vector<Racer>> snapshots_;
};

class OperationEngine {
public:
    OperationEngine(Repository &repository, JournalLog &journal);
    Racer registerRacer(const std::string &id, Car car, int pace, int grip);
    SprintResult sprint(const std::string &id, int laps, int traffic, Weather weather);
    Racer penalty(const std::string &id, int points);
private:
    Repository &repository_;
    JournalLog &journal_;
};

std::string toUpper(std::string text);
std::string toLower(std::string text);
Command parseLine(const std::string &line);
void checkKeys(const Command &command, const std::vector<std::string> &allowed);
i64 decodeInt(const Command &command, const std::string &key, i64 minimum,
              i64 maximum, bool required = true, i64 fallback = 0);
std::string decodeId(const Command &command, const std::string &key = "id",
                     bool required = true);
Car decodeCar(const Command &command, const std::string &key, bool required = true);
RacerStatus decodeStatus(const Command &command, const std::string &key, bool required = true);
Weather decodeWeather(const Command &command, const std::string &key, bool required = true);
Metric decodeMetric(const Command &command, const std::string &key, bool required = true);

std::string carName(Car car);
std::string statusName(RacerStatus status);
std::string metricName(Metric metric);
bool carFromName(const std::string &name, Car &car);
bool statusFromName(const std::string &name, RacerStatus &status);
bool weatherFromName(const std::string &name, Weather &weather);
bool metricFromName(const std::string &name, Metric &metric);

Racer makeRacer(const std::string &id, Car car, int pace, int grip);
bool validRacer(const Racer &racer);
i64 netOf(const Racer &racer);
i64 lapMillis(const Racer &racer, int traffic, Weather weather);
i64 raceTime(const Racer &racer, int laps, int traffic, Weather weather);
i64 awardPoints(i64 totalMs);

std::vector<Racer> filterRacers(const Repository &repository, const FilterSpec &spec);
std::vector<LeaderRow> leaderRows(const Repository &repository, Metric metric, int limit);
std::string carOfField(const Repository &repository);

std::string racerLine(const Racer &racer);
std::string inspectLine(const Racer &racer);
std::vector<std::string> renderFilter(const std::vector<Racer> &rows);
std::vector<std::string> renderLeaderboard(Metric metric, const std::vector<LeaderRow> &rows);
std::string renderReport(const Repository &repository);
i64 floorDiv(i64 total, i64 divisor);
i64 medianValue(std::vector<i64> values);
i64 percentile90(std::vector<i64> values);

} // namespace engine

#endif
