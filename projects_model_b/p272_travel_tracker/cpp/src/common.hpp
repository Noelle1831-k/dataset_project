#pragma once
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cctype>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok = 0, BadCmd, Syntax, DupField, MissingArg, BadArg,
                    BadInt, Range, Exists, NotFound, Empty };

std::string codeName(Status status);

struct Command {
    std::string name;
    std::map<std::string, std::string> fields;
    Status error = Status::Ok;
};

struct Trip {
    std::string id;
    std::string dest;
    i64 year = 0;
    i64 days = 0;
    i64 cost = 0;
    i64 rating = 0;
    std::string activity;
    i64 photos = 0;
};

struct Counters {
    i64 count = 0;
    i64 totalDays = 0;
    i64 totalCost = 0;
};

bool parseInt(const std::string &text, i64 low, i64 high, i64 &value, Status &error);
bool parseWord(const std::string &text, std::size_t maxLen, std::string &value, Status &error);
std::optional<Command> parseLine(const std::string &raw);

extern const char *const kActivities[5];
extern const char *const kTripFields[8];
Status buildTrip(const std::map<std::string, std::string> &fields, Trip &trip);
Status applyChanges(const Trip &trip, const std::map<std::string, std::string> &fields, Trip &updated);
std::string tripStatus(const Trip &trip);

class Registry {
public:
    const Trip *get(const std::string &tripId) const;
    Status add(const Trip &trip);
    std::optional<Trip> remove(const std::string &tripId);
    void replace(const Trip &trip);
    void restore(const std::string &tripId, const std::optional<Trip> &snapshot);
    std::vector<Trip> all() const;
    std::size_t count() const;
    Counters counters() const;
private:
    std::unordered_map<std::string, Trip> items_;
};

class JournalLog {
public:
    void recordAdd(const Trip &trip);
    void recordUpdate(const Trip &before);
    void recordRemove(const Trip &before);
    std::size_t depth() const;
    Status rollback(Registry &registry, int steps);
private:
    struct Entry { std::string kind; std::string tripId; std::optional<Trip> snapshot; };
    std::vector<Entry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    Status add(const std::map<std::string, std::string> &fields, std::vector<std::string> &lines);
    Status update(const std::map<std::string, std::string> &fields, std::vector<std::string> &lines);
    Status remove(const std::map<std::string, std::string> &fields, std::vector<std::string> &lines);
    Status rollback(const std::map<std::string, std::string> &fields, std::vector<std::string> &lines);
    Registry &registry();
private:
    Registry &registry_;
    JournalLog &journal_;
};

Status filterTrips(const std::vector<Trip> &trips, const std::map<std::string, std::string> &fields,
                   std::vector<Trip> &rows);
Status leaderboard(const std::vector<Trip> &trips, const std::map<std::string, std::string> &fields,
                   std::string &metric, std::vector<Trip> &rows);
std::string renderRow(const Trip &trip);
std::string renderRank(int rank, const Trip &trip, const std::string &metric);
Status computeReport(const std::vector<Trip> &trips, const std::map<std::string, std::string> &fields,
                     std::string &line);
}
