#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

struct Player {
    std::string team;
    std::string name;
    int attack;
    int defense;
    int stamina;
    int points;
};

struct Event {
    int tick;
    std::string text;
};

struct MatchState {
    bool ready;
    std::string sport;
    std::string home;
    std::string away;
    std::string venue;
    std::string weather;
    int total_ticks;
    int tick;
    int home_score;
    int away_score;
    int momentum;
    std::vector<Player> players;
    std::vector<Event> events;
    long long rng;
    bool finished;
};

MatchState new_state();
void reset_state(MatchState &state, const MatchState &fresh);
std::string side_name(const MatchState &state, const std::string &side);
std::string opponent(const std::string &side);
std::string team_side(const MatchState &state, const std::string &name);
std::vector<Player *> roster(MatchState &state, const std::string &side);
Player *find_player(MatchState &state, const std::string &name);
int effective(int value, int stamina);
int team_attack(MatchState &state, const std::string &side);
int team_defense(MatchState &state, const std::string &side);
Player *scoring_player(MatchState &state, const std::string &side, int index);
int sport_points(const std::string &sport, int roll);

std::vector<std::string> split_line(const std::string &line);
bool parse_int(const std::string &token, int low, int high, int &out);
bool valid_name(const std::string &token);
std::string upper(const std::string &token);
bool contains(const std::vector<std::string> &table, const std::string &key);
int clamp(int value, int low, int high);
bool is_sport(const std::string &name);

std::string init_match(MatchState &state, const std::vector<std::string> &args);
std::string sign_player(MatchState &state, const std::vector<std::string> &args);
std::string act_tick(MatchState &state, const std::vector<std::string> &args,
                     std::vector<MatchState> &stack);
int drift_momentum(int value);
void drain_squad(MatchState &state, const std::string &side, int cost);

void push_snapshot(MatchState &state, std::vector<MatchState> &stack);
std::string undo_match(MatchState &state, std::vector<MatchState> &stack);
void reset_history(std::vector<MatchState> &stack);
int history_count(const std::vector<MatchState> &stack);
bool history_available(const std::vector<MatchState> &stack);

std::string player_line(const Player &player);
std::string state_line(const MatchState &state);
std::vector<std::string> query_command(MatchState &state, const std::vector<std::string> &args);

int compare_players(const Player &left, const Player &right);
std::vector<Player *> ranked_players(MatchState &state);
std::vector<std::string> rank_command(MatchState &state, const std::vector<std::string> &args);

std::vector<int> player_points(MatchState &state);
int mean_of(const std::vector<int> &values);
int lower_median(std::vector<int> values);
int margin_of(const MatchState &state);
std::string leader_of(const MatchState &state);
std::string best_scorer(MatchState &state);
std::vector<std::string> stats_command(MatchState &state, const std::vector<std::string> &args);

std::vector<std::string> handle_line(MatchState &state, std::vector<MatchState> &stack,
                                     const std::string &line);

#endif
