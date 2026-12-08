#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

inline constexpr std::size_t MAX_TEAMS = 64;
inline constexpr i64 MAX_SCORE = 1000000;
inline constexpr i64 MAX_TICKS = 1000000;
inline constexpr i64 MAX_DELTA = 1000;
inline constexpr i64 MAX_TICK_STEP = 1000;
inline constexpr i64 MAX_STEPS = 100;
inline constexpr std::size_t MAX_JOURNAL = 1024;
inline constexpr const char *STATUS_ACTIVE = "ACTIVE";

enum class Status { Ok, BadArg, NotFound, Empty, Limit, Domain, Syntax };

struct Team {
    std::string team;
    i64 score = 0;
    i64 ticks = 0;
    i64 updates = 0;
    std::string status = STATUS_ACTIVE;
};

struct Snapshot {
    std::string team;
    i64 score = 0;
    i64 ticks = 0;
    i64 updates = 0;
};

using Args = std::map<std::string, std::string>;

struct LexResult {
    std::string command;
    Args args;
    std::string error;
};

bool is_team_token(const std::string &text);
bool parse_int(const std::string &text, i64 low, i64 high, i64 &out);
LexResult lex_line(const std::string &line);
bool has_shape(const Args &args, std::initializer_list<std::string> required);

bool make_team(const std::string &team_id, Team &out);
Status apply_update(Team &team, i64 delta, i64 ticks);

class Registry {
public:
    Status add(const Team &team);
    Team *get(const std::string &team_id);
    const Team *get(const std::string &team_id) const;
    bool contains(const std::string &team_id) const;
    std::vector<const Team *> all_teams() const;
    std::size_t count() const;
    i64 updates_total() const;
    bool restore(const Snapshot &snapshot);

private:
    std::map<std::string, Team> teams_;
};

class Journal {
public:
    bool has_capacity() const;
    Snapshot capture(const Team &team) const;
    bool append(const Snapshot &snapshot);
    std::size_t history() const;
    Status rollback(Registry &registry, i64 steps, i64 &count);

private:
    std::vector<Snapshot> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::vector<std::string> handle_register(const Args &args);
    std::vector<std::string> handle_update(const Args &args);
    std::vector<std::string> handle_rollback(const Args &args);
    Registry &registry();
    Journal &journal();

private:
    Registry &registry_;
    Journal &journal_;
};

std::vector<std::string> run_filter(const Registry &registry, const Args &args);
std::vector<std::string> run_leaderboard(const Registry &registry, const Args &args);

struct Metrics {
    std::size_t teams = 0;
    i64 updates = 0;
    i64 score_sum = 0;
    i64 score_mean = 0;
    i64 score_median = 0;
    i64 score_p90 = 0;
    i64 outliers = 0;
    i64 ticks_sum = 0;
    i64 ticks_mean = 0;
    i64 spread = 0;
    i64 history = 0;
};

Metrics compute_metrics(const std::vector<const Team *> &teams, i64 history);
std::string render_report(const Metrics &metrics);

struct RouteResult {
    std::vector<std::string> lines;
    bool stop = false;
};

RouteResult route_command(const std::string &command, const Args &args, OperationEngine &engine);
std::vector<std::string> run_stream(std::istream &input);
int run_cli();

}  // namespace engine
