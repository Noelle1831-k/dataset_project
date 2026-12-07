#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 MAX_RACERS = 64;
constexpr i64 MAX_RUNS = 12;
constexpr i64 MAX_NITRO = 3;
constexpr i64 TICK_LIMIT = 200;

struct Racer {
    std::string ident;
    i64 accel = 0;
    i64 top = 0;
    i64 grip = 0;
    i64 nitro = 0;
    std::vector<i64> runs;
    i64 totalRuns = 0;
    i64 best = -1;
    i64 bestScore = 0;
};

struct FieldSet {
    std::unordered_map<std::string, std::string> values;

    bool has(const std::string& key) const {
        return values.find(key) != values.end();
    }

    std::string at(const std::string& key) const {
        auto found = values.find(key);
        return found == values.end() ? std::string() : found->second;
    }
};

struct ParseResult {
    bool ok = false;
    std::string error;
    FieldSet fields;
};

struct Outcome {
    bool ok = false;
    std::vector<std::string> lines;
};

struct Registry {
    std::map<std::string, Racer> items;

    void clear();
    bool add(const Racer& racer);
    Racer* get(const std::string& ident);
    const Racer* get(const std::string& ident) const;
    bool remove(const std::string& ident);
    i64 count() const;
    std::vector<Racer> racers() const;
    std::vector<Racer> snapshot() const;
    void restore(const std::vector<Racer>& snapshot);
};

struct Journal {
    std::deque<std::vector<Racer>> entries;

    void clear();
    void record(const Registry& registry);
    i64 depth() const;
    bool rollback(Registry& registry, i64 steps);
};

struct World {
    bool initialized = false;
    i64 track = 0;
};

struct Engine {
    Registry registry;
    Journal journal;
    World world;

    Outcome init(const FieldSet& fields);
    Outcome registerRacer(const FieldSet& fields);
    Outcome loadout(const FieldSet& fields);
    Outcome run(const FieldSet& fields);
    Outcome rollback(const FieldSet& fields);
    Outcome leaderboard(const FieldSet& fields);
    Outcome execute(const std::string& command, const FieldSet& fields);
};

std::vector<std::string> tokenize(const std::string& line);
ParseResult parseFields(const std::vector<std::string>& tokens);
bool decodeInt(const std::string& raw, i64 low, i64 high, i64& out);
bool decodeId(const std::string& raw, std::string& out);
bool exactKeys(const FieldSet& fields,
               const std::vector<std::string>& required,
               const std::vector<std::string>& optional,
               std::string& error);

std::string classify(i64 accel, i64 top, i64 grip);
i64 scoreFor(i64 track, i64 ticks);
std::pair<i64, i64> simulate(const Racer& racer, i64 track);
std::pair<i64, i64> registerRun(Racer& racer, i64 track);

bool compareRank(const Racer& left, const Racer& right);
std::vector<Racer> filterRanked(const std::vector<Racer>& racers,
                                bool hasMinTop, i64 minTop);
std::vector<Racer> rankRacers(const std::vector<Racer>& racers, i64 limit,
                              bool hasMinTop, i64 minTop);

i64 meanTicks(const std::vector<Racer>& racers);
i64 medianTicks(const std::vector<Racer>& racers);
std::string summary(const std::vector<Racer>& racers);
std::vector<std::string> rankLines(const std::vector<Racer>& racers);

Outcome fail(const std::string& code);
Outcome accept(const std::vector<std::string>& lines);

}  // namespace engine

#endif
