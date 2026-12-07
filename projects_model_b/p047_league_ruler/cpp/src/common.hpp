#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

constexpr i64 MAX_TEAMS = 24;
constexpr i64 MAX_PLAYERS_PER_TEAM = 8;
constexpr i64 MAX_PLAYERS = 192;
constexpr i64 MAX_RATING = 1000;
constexpr i64 MAX_GOALS = 30;
constexpr i64 MAX_MATCHES = 800;
constexpr i64 MAX_STEPS = 500;
constexpr i64 MIN_BUDGET = 1000;
constexpr i64 MAX_BUDGET = 1000000;
constexpr i64 WIN_POINTS = 3;
constexpr i64 DRAW_POINTS = 1;

enum class Status {
    Ok = 0,
    BadArg,
    NotFound,
    Empty,
    Syntax,
    Bounds,
    Duplicate,
    Policy,
    Rollback
};

std::string status_code(Status status);

class ProtocolError {
public:
    explicit ProtocolError(Status status) : status_(status) {}
    Status status() const { return status_; }
    std::string code() const { return status_code(status_); }
private:
    Status status_;
};

[[noreturn]] void fail(Status status);

struct Team {
    std::string team_id;
    std::string name;
    i64 budget = 0;
    i64 rating = 0;
    i64 played = 0;
    i64 wins = 0;
    i64 draws = 0;
    i64 losses = 0;
    i64 goals_for = 0;
    i64 goals_against = 0;
    i64 points = 0;
    i64 payroll = 0;
    i64 players = 0;
    i64 goal_diff() const;
};

struct Contract {
    std::string player_id;
    std::string team_id;
    i64 salary = 0;
    i64 impact = 0;
};

struct Params {
    std::string command;
    std::unordered_map<std::string, std::string> values;
    bool has(const std::string &key) const { return values.count(key) != 0; }
};

struct Snapshot {
    std::vector<Team> teams;
    std::vector<Contract> contracts;
    i64 matches = 0;
    i64 goals = 0;
};

struct Registry {
    std::unordered_map<std::string, Team> teams;
    std::unordered_map<std::string, Contract> contracts;
    i64 matches = 0;
    i64 goals = 0;

    i64 team_count() const;
    i64 contract_count() const;
    void add_team(const Team &team);
    Team *find_team(const std::string &team_id);
    const Team *find_team(const std::string &team_id) const;
    void add_contract(const Contract &contract);
    std::vector<Contract> contracts_for_team(const std::string &team_id) const;
    Snapshot export_state() const;
    void restore_state(const Snapshot &snapshot);
    void record_match(i64 total_goals);
};

class Journal {
public:
    Snapshot capture(const Registry &registry) const;
    void commit(const Snapshot &snapshot);
    std::size_t depth() const;
    std::string rollback(Registry &registry, i64 steps);
private:
    std::deque<Snapshot> snapshots_;
};

class OperationEngine {
public:
    explicit OperationEngine(Registry *registry) : registry_(registry) {}
    std::string register_team(const Params &params);
    std::string sign_contract(const Params &params);
    std::string play_match(const Params &params);
private:
    Registry *registry_;
};

Params parse_command(const std::string &line);
void ensure_keys(const Params &params, const std::vector<std::string> &required,
                 const std::vector<std::string> &optional = {});
i64 require_int(const Params &params, const std::string &key, i64 low, i64 high);
std::string require_ident(const Params &params, const std::string &key, std::size_t max_len);

bool rank_less(const Team &left, const Team &right);
std::vector<std::string> filter_teams(const Registry &registry, i64 min_points, i64 max_budget);
std::vector<std::string> leaderboard(const Registry &registry, i64 limit);
i64 team_position(const Registry &registry, const std::string &team_id);

i64 median_points(const std::vector<Team> &teams);
std::string league_report(const Registry &registry);
std::vector<std::string> team_report(const Registry &registry, const std::string &team_id);

std::string outcome(i64 home_goals, i64 away_goals);
std::pair<i64, i64> match_income(i64 home_goals, i64 away_goals, const std::string &result);
void record_score(Team &team, i64 goals_for, i64 goals_against);
void apply_contract(Team &team, const Contract &contract);

}  // namespace engine

#endif
