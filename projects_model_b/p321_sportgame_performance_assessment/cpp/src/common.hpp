#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using Args = std::map<std::string, std::string>;

struct Athlete {
    std::string athlete;
    std::string sport;
    std::string position;
};

struct Record {
    i64 rec = 0;
    std::string athlete;
    std::string match;
    i64 goals = 0;
    i64 assists = 0;
    i64 minutes = 0;
    i64 rating = 0;
};

struct Reply {
    bool ok = false;
    std::vector<std::string> lines;
};

struct Aggregate {
    i64 games = 0;
    i64 goals = 0;
    i64 assists = 0;
    i64 minutes = 0;
    i64 ratingSum = 0;
    i64 rating = 0;
    i64 score = 0;
};

std::vector<std::string> splitTokens(const std::string &line);
bool parseArgs(const std::vector<std::string> &tokens, std::size_t start, Args &args);
bool parseInteger(const std::string &text, i64 &value);
bool exactKeys(const Args &args, std::initializer_list<const char *> required);
bool intKey(const Args &args, const char *key, i64 &value);
std::string commandOf(const std::vector<std::string> &tokens);

bool validToken(const std::string &text, std::size_t limit = 16);
bool validSport(const std::string &sport);
bool fieldInRange(const std::string &field, i64 value);
i64 impact(const Record &record);
i64 recordMetric(const Record &record, const std::string &metric);
bool makeAthlete(const std::string &athlete, const std::string &sport,
                 const std::string &position, Athlete &out);
bool makeRecord(i64 rec, const std::string &athlete, const std::string &match,
                i64 goals, i64 assists, i64 minutes, i64 rating, Record &out);

class Registry {
public:
    Registry() = default;
    void addAthlete(const Athlete &athlete);
    const Athlete *getAthlete(const std::string &athleteId) const;
    i64 nextRecordId();
    void addRecord(const Record &record);
    const Record *getRecord(i64 recId) const;
    bool setRecordField(i64 recId, const std::string &field, i64 value);
    bool removeRecord(i64 recId);
    bool matchExists(const std::string &athleteId, const std::string &match) const;
    std::vector<Record> recordsFor(const std::string &athleteId) const;
    Aggregate aggregate(const std::string &athleteId) const;
    void restore(const Registry &snapshot);
    std::size_t athleteCount() const;
    std::size_t recordCount() const;
    std::vector<Record> allRecords() const;
    std::vector<Athlete> allAthletes() const;

private:
    std::unordered_map<std::string, Athlete> athletes_;
    std::map<i64, Record> records_;
    i64 nextRec_ = 1;
};

class Journal {
public:
    std::size_t depth() const;
    void capture(const Registry &registry);
    std::string canUndo(i64 steps) const;
    bool undo(Registry &registry, i64 steps);
    void clear();
    std::size_t lastSize() const;

private:
    std::vector<Registry> snapshots_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    Reply handle(const std::string &command, const std::vector<std::string> &tokens);
    Registry &registry;

private:
    Journal &journal_;
    Reply fail(const std::string &code) const;
    Reply registerAthlete(const Args &args);
    Reply logMatch(const Args &args);
    Reply updateRecord(const Args &args);
    Reply removeRecord(const Args &args);
    Reply rollback(const Args &args);
};

Reply runFilter(const Registry &registry, const std::vector<std::string> &tokens);
Reply runLeaderboard(const Registry &registry, const std::vector<std::string> &tokens);
Reply runReport(const Registry &registry, const std::vector<std::string> &tokens);

} // namespace engine

#endif
