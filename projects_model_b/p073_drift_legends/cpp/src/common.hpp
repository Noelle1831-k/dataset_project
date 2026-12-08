#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Run {
    std::string driver;
    std::string car;
    std::string grade;
    i64 speed = 0;
    i64 angle = 0;
    i64 combo = 0;
    i64 score = 0;
};

struct FieldSet {
    std::unordered_map<std::string, std::string> values;
};

struct InputLine {
    std::string command;
    std::vector<std::string> tokens;
    bool blank = true;
};

struct Registry {
    std::map<std::string, Run> runs;
    bool contains(const std::string &driver) const;
    const Run *find(const std::string &driver) const;
    void put(const Run &run);
    bool drop(const std::string &driver);
    std::vector<Run> allRuns() const;
    std::size_t count() const;
    std::vector<Run> snapshot() const;
    void restore(const std::vector<Run> &records);
};

struct Journal {
    struct Entry {
        std::string operation;
        std::vector<Run> state;
    };
    std::vector<Entry> entries;
    void record(const std::string &operation, const Registry &registry);
    std::size_t depth() const;
    int rollback(Registry &registry, int steps);
};

struct Engine {
    Registry registry;
    Journal journal;
    std::vector<std::string> registerRun(const std::vector<std::string> &tokens);
    std::vector<std::string> updateRun(const std::vector<std::string> &tokens);
    std::vector<std::string> removeRun(const std::vector<std::string> &tokens);
    std::vector<std::string> rollback(const std::vector<std::string> &tokens);
};

struct Summary {
    i64 count = 0;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 best = 0;
    i64 spread = 0;
    i64 legends = 0;
};

InputLine splitLine(const std::string &line);
bool parseFields(const std::vector<std::string> &tokens, FieldSet &fields);
bool exactFields(const FieldSet &fields, const std::vector<std::string> &wanted);
bool parseIntStrict(const std::string &raw, i64 low, i64 high, i64 &out);
bool parseWord(const std::string &raw, std::string &out, std::size_t limit = 16);
bool validCar(const std::string &car);
i64 computeScore(const std::string &car, i64 speed, i64 angle, i64 combo);
std::string classify(i64 score, i64 combo);
Run buildRun(const std::string &driver, const std::string &car, i64 speed, i64 angle, i64 combo);
std::string statusCode(Status status);
std::vector<Run> orderRuns(const std::vector<Run> &runs);
std::vector<Run> filterRuns(const std::vector<Run> &runs, const std::string &car, i64 minimum);
std::vector<Run> leaderboard(const std::vector<Run> &runs, std::size_t top);
Summary summarize(const std::vector<Run> &runs);
std::string renderReport(const Summary &summary);
std::vector<std::string> renderFilter(const std::vector<Run> &runs);
std::vector<std::string> renderBoard(const std::vector<Run> &runs);
}  // namespace engine
