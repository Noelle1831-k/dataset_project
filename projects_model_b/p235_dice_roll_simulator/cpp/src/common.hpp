#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, BadSyntax, Range, State, NotFound, Empty };

struct Token {
    std::string key;
    std::string raw;
};

struct Command {
    std::string name;
    std::vector<Token> args;
};

struct Config {
    i64 sides = 6;
    i64 count = 2;
    i64 seed = 1;
    i64 threshold = 0;
};

struct Roll {
    i64 id = 0;
    std::vector<i64> dice;
    i64 sum = 0;
    i64 minv = 0;
    i64 maxv = 0;
    i64 distinct = 0;
    i64 straight = 0;
    i64 uniform = 0;
    i64 score = 0;
};

std::string statusError(Status status);
Command tokenize(const std::string &line, Status &status);
bool decodeUint(const std::string &raw, i64 lo, i64 hi, i64 &out, Status &status);
bool collect(const std::vector<Token> &args, const std::map<std::string, std::pair<i64, i64>> &spec,
             const std::map<std::string, i64> &defaults, std::map<std::string, i64> &values,
             Status &status);
bool rejectKeys(const std::vector<Token> &args, const std::vector<std::string> &allowed, Status &status);

struct Step {
    i64 state;
    i64 face;
};

Step advance(i64 state, i64 sides);
bool isUniform(const std::vector<i64> &values);
bool isStraight(const std::vector<i64> &values);
i64 scoreOf(const std::vector<i64> &values);
Roll buildRoll(i64 id, const std::vector<i64> &values);

struct Registry {
    std::map<i64, Roll> rolls;
    std::vector<i64> order;
    i64 nextId = 1;
    Roll insert(const std::vector<i64> &values);
    const Roll *get(i64 id) const;
    bool remove(i64 id);
    i64 size() const;
    const Roll *last() const;
    std::vector<Roll> all() const;
    std::vector<i64> sums() const;
    std::pair<i64, i64> totals() const;
};

struct JournalEntry {
    i64 seq = 0;
    i64 rollId = 0;
    i64 sum = 0;
};

struct Journal {
    std::vector<JournalEntry> entries;
    i64 seq = 0;
    JournalEntry record(const Roll &roll);
    i64 depth() const;
    std::vector<i64> snapshot() const;
    std::vector<JournalEntry> rollback(i64 amount, Registry &registry);
    i64 lastId() const;
    bool contains(i64 rollId) const;
};

struct Engine {
    bool ready = false;
    Config cfg;
    i64 rng = 1;
    i64 streak = 0;
    Registry registry;
    Journal journal;
    Status init(const std::vector<Token> &args, std::vector<std::string> &out);
    Status roll(const std::vector<Token> &args, std::vector<std::string> &out);
    Status evaluate(const std::vector<Token> &args, std::vector<std::string> &out);
    Status undo(const std::vector<Token> &args, std::vector<std::string> &out);
    std::vector<std::string> checkAlert(const Roll &roll);
};

std::vector<Roll> filterBySum(const std::vector<Roll> &records, i64 low, i64 high);
std::vector<Roll> sortRolls(const std::vector<Roll> &records);
std::vector<std::string> leaderboard(const std::vector<Roll> &records, i64 k);
std::pair<i64, i64> scanExtremes(const std::vector<Roll> &records);

struct Stats {
    i64 n = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 minv = 0;
    i64 maxv = 0;
    i64 p25 = 0;
    i64 p75 = 0;
    i64 sd = 0;
};

i64 isqrt(i64 value);
i64 percentile(const std::vector<i64> &values, i64 pct);
Stats computeStats(const std::vector<i64> &sums);
std::string formatStats(const Stats &stats);

}

#endif
