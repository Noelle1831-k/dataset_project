#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using OptMap = std::map<std::string, std::string>;

enum class Status { Ok = 0, BadArg, NotFound, Empty };

struct Body {
    i64 dist;
    i64 base;
};

extern const std::map<std::string, Body> BODIES;
extern const std::map<std::string, i64> MODES;
extern const std::map<std::string, i64> UPGRADE_COSTS;

struct Mission {
    std::string mid;
    std::string at;
    i64 fuel = 0;
    i64 fuel_max = 0;
    i64 hull = 0;
    i64 hull_max = 0;
    i64 credits = 0;
    i64 lab = 0;
    i64 science = 0;
    i64 scans = 0;
    i64 alerts = 0;
    Mission clone() const;
};

i64 route_cost(const std::string &origin, const std::string &target);
i64 scan_gain(const std::string &body, const std::string &mode, i64 lab);
i64 deep_damage(const std::string &body);

struct ParseError : std::runtime_error {
    std::string code;
    explicit ParseError(const std::string &value);
};

struct OpError : std::runtime_error {
    std::string code;
    explicit OpError(const std::string &value);
};

struct Parsed {
    std::string command;
    OptMap options;
};

Parsed tokenize(const std::string &line);
void allow_only(const OptMap &options, const std::vector<std::string> &allowed);
i64 int_arg(const OptMap &options, const std::string &key, i64 low, i64 high);
i64 int_arg(const OptMap &options, const std::string &key, i64 low, i64 high, i64 fallback);
std::string text_arg(const OptMap &options, const std::string &key, std::size_t maximum = 12);
std::string enum_arg(const OptMap &options, const std::string &key,
                     const std::vector<std::string> &allowed, std::size_t maximum);
std::string mission_id(const OptMap &options);

class Registry {
public:
    void add(const Mission &mission);
    Mission *find(const std::string &mid);
    const Mission *find(const std::string &mid) const;
    std::vector<Mission> all() const;
    std::size_t count() const;
    std::vector<Mission> snapshot() const;
    void restore(const std::vector<Mission> &rows);
private:
    std::unordered_map<std::string, Mission> missions_;
};

class Journal {
public:
    void record(const std::vector<Mission> &snapshot);
    std::size_t depth() const;
    bool can_rollback(std::size_t steps) const;
    bool rollback(Registry &registry, std::size_t steps);
private:
    std::vector<std::vector<Mission>> history_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::vector<std::string> init(const OptMap &options);
    std::vector<std::string> move(const OptMap &options);
    std::vector<std::string> scan(const OptMap &options);
    std::vector<std::string> upgrade(const OptMap &options);
private:
    Mission &required(const std::string &mid);
    void record();
    std::vector<std::string> reserve_alerts(Mission &mission);
    Registry &registry_;
    Journal &journal_;
};

std::vector<Mission> filter_missions(const std::vector<Mission> &missions, const std::string *body);
std::vector<Mission> rank_missions(const std::vector<Mission> &missions, const std::string &sort_key,
                                  bool descending, std::size_t top);

i64 median_of(std::vector<i64> values);
std::map<std::string, i64> summarize(const std::vector<Mission> &missions);
std::string render_summary(const std::map<std::string, i64> &summary);
std::string render_mission(const Mission &mission);
std::string render_rank(std::size_t place, const Mission &mission);
} // namespace engine
