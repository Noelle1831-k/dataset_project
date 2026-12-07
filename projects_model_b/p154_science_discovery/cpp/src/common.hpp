#pragma once
#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;
using Pairs = std::map<std::string, std::string>;

enum class Status {
    Ok = 0, BadArg, Syntax, Field, Tier, Range, BadState,
    Duplicate, NotFound, State, Limit, Noop, Empty, Command
};

enum class ExperimentState { Open = 0, Active, Verified, Removed };

struct Experiment {
    std::string id;
    std::string field;
    int tier = 1;
    ExperimentState state = ExperimentState::Open;
    i64 score = 0;
    i64 samples = 0;
    i64 runs = 0;
    int revision = 1;
    int active = 1;
};

struct Query {
    bool hasField = false;
    bool hasState = false;
    std::string field;
    std::string state;
    i64 minScore = 0;
    std::string sort = "score";
    int limit = 10;
};

struct FilterResult {
    int total = 0;
    std::vector<Experiment> rows;
};

struct MetricReport {
    int visible = 0;
    std::array<int, 4> states{0, 0, 0, 0};
    i64 sum = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 maxScore = 0;
    i64 minScore = 0;
    int outliers = 0;
};

struct Result {
    Status code = Status::Ok;
    std::string line;
};

class Registry {
public:
    bool add(const Experiment &experiment);
    Experiment *find(const std::string &id);
    const Experiment *find(const std::string &id) const;
    void put(const Experiment &experiment);
    std::vector<Experiment> all() const;
    int count() const;
    int visibleCount() const;
private:
    std::unordered_map<std::string, Experiment> items_;
};

class Journal {
public:
    bool record(const Experiment &experiment);
    bool restore(const std::string &id, Experiment &out);
    int depth(const std::string &id) const;
    static constexpr int kHistoryLimit = 128;
private:
    std::unordered_map<std::string, std::deque<Experiment>> stacks_;
};

std::vector<std::string> tokenize(const std::string &line);
bool validId(const std::string &token);
bool parseInteger(const std::string &token, i64 low, i64 high, i64 &value);
bool decodePairs(const std::vector<std::string> &tokens,
                 const std::vector<std::string> &allowed, Pairs &values);
bool knownCommand(const std::string &command);
const char *errorName(Status code);

bool validField(const std::string &field);
int fieldWeight(const std::string &field);
Experiment makeExperiment(const std::string &id, const std::string &field, int tier);
std::string stateName(ExperimentState state);
bool validStateName(const std::string &name);
ExperimentState stateForScore(i64 score);
i64 applyRun(Experiment &experiment, i64 amount);

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    Result registerExperiment(const std::string &id, const std::string &field, int tier);
    Result run(const std::string &id, i64 samples);
    Result update(const std::string &id, int tier);
    Result remove(const std::string &id);
    Result rollback(const std::string &id);
private:
    Registry &registry_;
    Journal &journal_;
};

Status buildQuery(const Pairs &pairs, Query &query);
FilterResult filterExperiments(const Registry &registry, const Query &query);
std::vector<std::string> renderFilter(const FilterResult &result);
MetricReport evaluateMetrics(const Registry &registry);
std::vector<std::string> renderReport(const MetricReport &report);
}  // namespace engine
