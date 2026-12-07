#pragma once

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
constexpr i64 MAX_DISTANCE = 1000000;
constexpr i64 MAX_MINUTES = 1440;
constexpr i64 MAX_TRAFFIC = 10000;
constexpr i64 MAX_ACTUAL = 10000;

enum class Status { Ok = 0, BadArg, NotFound, Empty, Conflict };

struct Field {
    std::string key;
    std::string value;
};

struct Trip {
    std::string tid;
    std::string mode;
    i64 distance_m = 0;
    i64 base_min = 0;
    i64 traffic_bps = 0;
    i64 wait_min = 0;
    int status = 0;
    i64 actual_min = -1;
    i64 estimate_min = 0;
};

struct Result {
    bool ok = false;
    std::vector<std::string> lines;
    std::string error;
};

inline Result success(std::vector<std::string> lines) {
    Result result;
    result.ok = true;
    result.lines = std::move(lines);
    return result;
}

inline Result failure(std::string message) {
    Result result;
    result.ok = false;
    result.error = std::move(message);
    return result;
}

namespace lex {
bool splitLine(const std::string &line, std::string &command, std::vector<std::string> &tokens);
bool parseFields(const std::vector<std::string> &tokens, std::vector<Field> &fields, std::string &error);
std::string checkAllowed(const std::vector<Field> &fields, const std::vector<std::string> &allowed);
std::string requireFields(const std::vector<Field> &fields, const std::vector<std::string> &required);
bool parseInteger(const std::string &value, const std::string &key, i64 low, i64 high,
                  i64 &out, std::string &error);
bool parseIdentifier(const std::string &value, std::string &out, std::string &error);
bool parseEnum(const std::string &value, const std::vector<std::string> &allowed,
               const std::string &key, std::string &out, std::string &error);
} // namespace lex

namespace dom {
const std::vector<std::string> &modeNames();
const std::vector<std::string> &statusNames();
i64 computeEstimate(const std::string &mode, i64 distance_m, i64 base_min,
                    i64 traffic_bps, i64 wait_min);
Trip createTrip(const std::string &tid, const std::string &mode, i64 distance_m,
                i64 base_min, i64 traffic_bps, i64 wait_min);
void refreshEstimate(Trip &trip);
std::string statusName(int status);
bool isLate(const Trip &trip);
i64 lateMinutes(const Trip &trip);
} // namespace dom

class Registry {
public:
    void put(const Trip &trip);
    Trip *find(const std::string &tid);
    const Trip *find(const std::string &tid) const;
    bool erase(const std::string &tid);
    std::vector<Trip> allTrips() const;
    std::size_t size() const;
    std::size_t countStatus(int status) const;
    std::vector<std::size_t> statusCounts() const;
    std::map<std::string, std::size_t> modeCounts() const;

private:
    std::unordered_map<std::string, Trip> trips_;
};

struct UndoRecord {
    std::string tid;
    bool existed = false;
    Trip trip;
};

class Journal {
public:
    explicit Journal(std::size_t capacity = 4096);
    void recordAbsent(const std::string &tid);
    void recordBefore(const Trip &trip);
    std::size_t depth() const;
    i64 rollback(Registry &registry, i64 steps);

private:
    std::deque<UndoRecord> records_;
    std::size_t capacity_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    Result registerTrip(const std::vector<Field> &fields);
    Result updateTrip(const std::vector<Field> &fields);
    Result startTrip(const std::vector<Field> &fields);
    Result completeTrip(const std::vector<Field> &fields);
    Result removeTrip(const std::vector<Field> &fields);
    Result filterTrips(const std::vector<Field> &fields);
    Result reportTrips(const std::vector<Field> &fields);
    Result rollbackTrips(const std::vector<Field> &fields);

private:
    Registry &registry_;
    Journal &journal_;
};

namespace srch {
std::vector<Trip> selectTrips(const std::vector<Trip> &trips, const std::string &mode,
                              const std::string &status, i64 low, i64 high,
                              const std::string &sortKey, const std::string &order,
                              i64 limit);
std::vector<Trip> bestByEstimate(const std::vector<Trip> &trips, std::size_t limit);
} // namespace srch

namespace met {
std::string formatTrip(const Trip &trip);
std::string reportLine(const Registry &registry);
} // namespace met

} // namespace engine
