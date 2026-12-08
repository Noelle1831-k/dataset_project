#pragma once

#include <algorithm>
#include <cctype>
#include <charconv>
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

enum class Status { Ok, BadArg, NotFound, Empty };

struct EngineError {
    std::string code;
    explicit EngineError(std::string value) : code(std::move(value)) {}
};

[[noreturn]] inline void fail(const std::string &code) {
    throw EngineError(code);
}

using Pairs = std::map<std::string, std::string>;

struct Trip {
    std::string id;
    std::string origin;
    std::string destination;
    std::string mode;
    i64 distance_m = 0;
    i64 duration_min = 0;
    i64 cost_cents = 0;
    i64 seats = 0;
};

struct FilterSpec {
    bool has_mode = false;
    bool has_origin = false;
    bool has_destination = false;
    bool has_max_duration = false;
    bool has_max_cost = false;
    std::string mode;
    std::string origin;
    std::string destination;
    i64 max_duration = 0;
    i64 max_cost = 0;
};

struct PlanResult {
    Status status = Status::Empty;
    Trip trip;
    i64 score = 0;
};

struct Stats {
    i64 count = 0;
    i64 total_distance_m = 0;
    i64 total_duration_min = 0;
    i64 total_cost_cents = 0;
    i64 mean_cost_cents = 0;
    i64 median_cost_cents = 0;
    i64 p90_duration_min = 0;
    i64 outliers = 0;
    i64 bus = 0;
    i64 car = 0;
    i64 rail = 0;
    i64 walk = 0;
};

const std::vector<std::string> &modes();
const std::vector<std::string> &register_keys();
bool is_mode(const std::string &value);
i64 mode_penalty(const std::string &mode);

std::vector<std::string> tokenize_line(const std::string &line);
Pairs parse_pairs(const std::vector<std::string> &tokens);
i64 parse_int(const std::string &text, i64 low, i64 high);
std::string parse_token(const std::string &text, std::size_t limit = 32);
void require_exact(const Pairs &pairs, const std::vector<std::string> &keys);
void optional_keys(const Pairs &pairs, const std::vector<std::string> &keys);

Trip build_trip(const Pairs &pairs);
Trip apply_changes(const Trip &trip, const Pairs &pairs);
i64 score_of(const Trip &trip);

class Registry {
public:
    bool contains(const std::string &id) const;
    void add(const Trip &trip);
    Trip get(const std::string &id) const;
    void replace(const Trip &trip);
    void remove(const std::string &id);
    std::vector<Trip> all_trips() const;
    std::size_t size() const;
    std::vector<Trip> snapshot() const;
    void restore(const std::vector<Trip> &trips);
    std::map<std::string, i64> mode_counts() const;

private:
    std::unordered_map<std::string, Trip> items_;
};

class JournalLog {
public:
    explicit JournalLog(std::size_t capacity = 500);
    void record(const std::vector<Trip> &state);
    std::size_t depth() const;
    std::vector<Trip> rollback(i64 steps);
    void clear();

private:
    std::deque<std::vector<Trip>> history_;
    std::size_t capacity_;
};

class Operations {
public:
    Operations(Registry &registry, JournalLog &journal);
    std::string register_trip(const Pairs &pairs);
    std::string update(const Pairs &pairs);
    std::string remove(const Pairs &pairs);
    i64 rollback(const Pairs &pairs);
    Registry &registry();

private:
    Registry &registry_;
    JournalLog &journal_;
};

std::vector<Trip> filter_trips(const std::vector<Trip> &trips, const FilterSpec &spec);
PlanResult plan_best(const std::vector<Trip> &trips, const std::string &origin,
                     const std::string &destination, i64 max_duration, i64 budget);
Stats calculate(const std::vector<Trip> &trips);
std::vector<std::string> format_filter(const std::vector<Trip> &trips);
std::vector<std::string> format_plan(const Trip &trip, i64 score);
std::vector<std::string> format_report(const std::vector<Trip> &trips);

}  // namespace engine
