#pragma once
#include <algorithm>
#include <cctype>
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

enum class Status { Ok, BadArg, NotFound, Empty };

struct LexError {
    std::string code;
    explicit LexError(std::string value) : code(std::move(value)) {}
};

using Params = std::map<std::string, std::string>;

struct Vehicle {
    std::string id;
    std::string name;
    std::string klass;
    i64 grip = 0;
    i64 power = 0;
    i64 mass = 0;
    i64 durability = 0;
    i64 tunes = 0;
};

struct Attempt {
    std::string id;
    int stage = 0;
    std::string weather;
    i64 time_ms = 0;
    i64 wear = 0;
    std::string status;
};

struct RegistryState {
    std::unordered_map<std::string, Vehicle> vehicles;
    std::vector<Attempt> results;
};

struct Stats {
    i64 n = 0;
    i64 best = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 spread = 0;
    i64 outliers = 0;
};

std::string lower_copy(const std::string &text);
std::vector<std::string> split_line(const std::string &line, std::string &command);
Params decode_pairs(const std::vector<std::string> &tokens);
i64 decode_int(const std::string &text, i64 low, i64 high);
std::string decode_id(const std::string &text);
std::string decode_name(const std::string &text);
const std::string &require_param(const Params &params, const std::string &key);

std::string normalize_class(const std::string &text);
std::string normalize_weather(const std::string &text);
bool is_class(const std::string &text);
bool is_weather(const std::string &text);
Attempt simulate(const Vehicle &car, int stage, const std::string &weather, i64 surface);

class Registry {
public:
    void add(const Vehicle &car);
    Vehicle *get(const std::string &id);
    const Vehicle *get(const std::string &id) const;
    void append_result(const Attempt &row);
    size_t count() const;
    size_t attempt_count(const std::string &id) const;
    size_t attempt_count() const;
    size_t status_count(const std::string &id, const std::string &status) const;
    size_t class_count(const std::string &klass) const;
    RegistryState snapshot() const;
    void restore(const RegistryState &state);
    const std::vector<Attempt> &results() const;
    std::vector<Attempt> &results();
private:
    std::unordered_map<std::string, Vehicle> vehicles_;
    std::vector<Attempt> results_;
};

class Journal {
public:
    explicit Journal(Registry &registry);
    void capture(const std::string &label);
    size_t depth() const;
    bool rollback(size_t steps, size_t &remaining);
    std::vector<std::string> recent_labels(size_t limit) const;
private:
    Registry &registry_;
    std::vector<RegistryState> snapshots_;
    std::vector<std::string> labels_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::vector<std::string> register_vehicle(const Params &params);
    std::vector<std::string> tune(const Params &params);
    std::vector<std::string> run(const Params &params);
    std::vector<std::string> rollback(const Params &params);
private:
    Registry &registry_;
    Journal &journal_;
};

std::vector<std::string> query(Registry &registry, const Params &params);
std::vector<std::string> leaderboard(Registry &registry, const Params &params);
Stats summarize(const std::vector<i64> &values);
std::vector<std::string> report_lines(const Vehicle &car, Registry &registry);
}  // namespace engine
