#ifndef GALACTIC_DEFENDER_APP_HPP
#define GALACTIC_DEFENDER_APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

struct Ship {
    int id;
    int planet;
    int attack;
    int hull;
    int fuel;
    int kills;
    int alive;
};

struct GameState {
    int planet_count;
    bool initialized;
    std::vector<Ship> ships;
};

struct History {
    std::vector<GameState> snapshots;
};

struct OpResult {
    bool ok;
    std::string message;
};

struct RankItem {
    int id;
    int planet;
    int kills;
    int attack;
    int hull;
    int score;
};

struct Analytics {
    int ships;
    int alive;
    int total_attack;
    int total_hull;
    int total_fuel;
    int kills;
    int mean_attack;
    int median_attack;
    int best_planet;
    int best_score;
};

namespace parser {
std::vector<std::string> tokenize(const std::string &line);
std::string upper(const std::string &token);
bool parse_int(const std::string &token, int &value);
bool parse_bounded(const std::string &token, int low, int high, int &value);
}

GameState create_state(int planets);
int state_capacity(const GameState &state);
int planet_value(int planet, int planet_count);
Ship *find_ship(GameState &state, int ship_id);
const Ship *find_ship(const GameState &state, int ship_id);
int alive_count(const GameState &state);
void add_ship(GameState &state, const Ship &ship);
std::vector<int> ship_ids_at(const GameState &state, int planet);

void history_reset(History &history);
int history_size(const History &history);
void history_record(History &history, const GameState &state);
bool history_undo(History &history, int steps, GameState &restored);

OpResult op_deploy(GameState &state, History &history,
                   const std::vector<std::string> &args);
OpResult op_move(GameState &state, History &history,
                 const std::vector<std::string> &args);
OpResult op_engage(GameState &state, History &history,
                   const std::vector<std::string> &args);

OpResult handle_query(const GameState &state,
                      const std::vector<std::string> &args);

std::vector<RankItem> rank_ships(const GameState &state);
int ship_score(const Ship &ship);
Analytics compute_stats(const GameState &state);
int median_attack(const std::vector<int> &values);

#endif
