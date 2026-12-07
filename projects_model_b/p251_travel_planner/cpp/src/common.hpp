#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Fields = std::map<std::string, std::string>;
using Lines = std::vector<std::string>;

enum class Mode : int { Car = 0, Rail = 1, Bus = 2, Air = 3 };
enum class Status { Ok, BadArg, NotFound, Empty, Duplicate, Syntax, Range };

static const int MODE_COUNT = 4;
static const i64 MAX_DISTANCE = 20000;
static const i64 MAX_BUDGET = 10000000;
static const i64 MAX_PRIORITY = 100;
static const int HISTORY_CAP = 256;
static const i64 COST_MAX = 100000000;
static const i64 TIME_MAX = 1000000;
static const int N_DEFAULT = 10;
static const int N_MAX = 100;
static const std::size_t TOKEN_MAX = 64;

struct Fault {
    std::string code;
};

[[noreturn]] inline void fail(const char *code) {
    throw Fault{std::string(code)};
}

struct Route {
    std::string id;
    std::string origin;
    std::string dest;
    Mode mode;
    i64 distance;
    i64 budget;
    i64 priority;
    i64 cost;
    i64 minutes;
    i64 score;
    i64 over;
};

class Registry {
public:
    void add(const Route &route);
    bool has(const std::string &id) const;
    const Route &get(const std::string &id) const;
    void replace(const Route &route);
    void remove(const std::string &id);
    std::size_t size() const;
    std::vector<Route> all() const;
    std::vector<Route> snapshot() const;
    void load(const std::vector<Route> &snap);
    std::array<i64, MODE_COUNT> mode_counts() const;
private:
    std::unordered_map<std::string, Route> items_;
    std::vector<std::string> order_;
};

class Journal {
public:
    void push(const Registry &reg);
    std::size_t depth() const;
    std::size_t restore(Registry &reg, std::size_t steps);
private:
    std::vector<std::vector<Route> > entries_;
};

struct Engine {
    Registry reg;
    Journal journal;
};

Lines tokenize(const std::string &line);
Fields decode_kv(const Lines &tokens);
void allow_only(const Fields &fields, const Lines &allowed);
void require_keys(const Fields &fields, const Lines &keys);
bool has_key(const Fields &fields, const std::string &key);
i64 read_int(const Fields &fields, const std::string &key, i64 low, i64 high,
             bool required, i64 fallback);
std::string read_id(const Fields &fields, const std::string &key);
std::string read_code(const Fields &fields, const std::string &key);
Mode read_mode(const Fields &fields, const std::string &key);
bool optional_mode(const Fields &fields, const std::string &key, Mode &out);
bool optional_code(const Fields &fields, const std::string &key, std::string &out);

const char *mode_name(Mode mode);
i64 compute_cost(Mode mode, i64 distance);
i64 compute_minutes(Mode mode, i64 distance);
i64 compute_score(const Route &route, i64 cost, i64 minutes);
void refresh(Route &route);
Route build_route(const std::string &id, const std::string &origin,
                  const std::string &dest, Mode mode, i64 distance,
                  i64 budget, i64 priority);
std::string describe(const Route &route);

Lines apply_create(Engine &engine, const Fields &fields);
Lines apply_update(Engine &engine, const Fields &fields);
Lines apply_remove(Engine &engine, const Fields &fields);
Lines apply_rollback(Engine &engine, const Fields &fields);
Lines apply_plan(Engine &engine, const Fields &fields);
Lines apply_filter(Engine &engine, const Fields &fields);
Lines apply_leaderboard(Engine &engine, const Fields &fields);
Lines apply_report(Engine &engine, const Fields &fields);

}  // namespace engine
