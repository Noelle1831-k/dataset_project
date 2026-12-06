#pragma once

#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

constexpr long long LR_MAX_INT = 1000000000LL;
constexpr int LR_MAX_TEAMS = 64;
constexpr int LR_MAX_PLAYERS = 512;
constexpr int LR_MAX_OPS = 2048;

struct Team {
    int team_id = 0;
    std::string name;
    int market = 0;
    long long fanbase = 0;
    int played = 0;
    int won = 0;
    int drawn = 0;
    int lost = 0;
    int gf = 0;
    int ga = 0;
    int points = 0;

    int goal_diff() const;
};

struct Player {
    int player_id = 0;
    int team_id = 0;
    std::string name;
    std::string role;
    int rating = 0;
    long long salary = 0;
};

struct State {
    long long budget = 0;
    long long base_budget = 0;
    long long wage_cap = 0;
    long long wage_bill = 0;
    long long revenue = 0;
    int goals = 0;
    int matches = 0;
    bool initialized = false;
    std::map<int, Team> teams;
    std::map<int, Player> players;
};

struct Operation {
    std::string kind;
    int p1 = 0;
    int p2 = 0;
    int p3 = 0;
    int p4 = 0;
    std::string name;
    std::string role;
    long long amount = 0;
};

std::vector<std::string> tokenize(const std::string& line);
bool parse_uint(const std::string& token, long long limit, long long& value);
bool valid_name(const std::string& token);
bool valid_role(const std::string& token);

bool team_exists(const State& state, int team_id);
bool player_exists(const State& state, int player_id);
bool team_has_capacity(const State& state);
void reset_runtime(State& state);

std::string create_team(State& state, int team_id, const std::string& name, int market);
std::string sign_player(State& state, int player_id, int team_id, const std::string& name,
                        const std::string& role, int rating, long long salary);
std::string record_match(State& state, int home_id, int away_id, int home_goals, int away_goals);
std::string update_player(State& state, int player_id, int rating, long long salary);
std::string release_player(State& state, int player_id);
std::string apply_op(State& state, const Operation& op);

void record_op(std::vector<Operation>& ops, const Operation& op);
std::string replay(State& state, const std::vector<Operation>& ops);
std::string undo(State& state, std::vector<Operation>& ops, int count);

std::vector<Team> rank_teams(const State& state);
std::vector<Player> rank_players(const State& state, int limit);
const Team* leader(const State& state);

std::vector<std::string> query_team(const State& state, int team_id);
std::vector<std::string> query_players(const State& state, int team_id, const std::string& role);
std::vector<std::string> query_standings(const State& state);
std::vector<std::string> query_top(const State& state, int limit);

std::vector<std::string> build_stats(const State& state);
