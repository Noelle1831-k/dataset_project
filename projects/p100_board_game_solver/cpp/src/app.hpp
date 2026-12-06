#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

const int MAX_CELL = 9;
const int MAX_BOARD = 100;
const int MAX_STEPS = 3;
const int MAX_RESOURCE = 1000000;
const long long INT_LIMIT = 2147483647LL;

struct Player {
    std::string id;
    int pos;
    int res;
    int score;
};

struct HistoryEntry {
    std::string kind;
    std::string id;
    int pos;
    int res;
    int score;
    int cell;
    int value;
};

struct GameState {
    int n;
    std::vector<int> cells;
    std::map<std::string, Player> players;
    std::vector<HistoryEntry> history;
    int tick;
    int consumed;
    bool ready;
};

typedef std::vector<std::string> Lines;

Lines tokenize(const std::string &line);
bool is_identifier(const std::string &token);
bool parse_integer(const std::string &token, long long &out);
bool parse_positive(const std::string &token, int low, int high, int &out);
std::string command_of(const Lines &tokens);
int clamp_int(int value, int low, int high);

GameState new_state();
void reset_state(GameState &state, int n);
bool is_ready(const GameState &state);
bool in_bounds(const GameState &state, int pos);
Player *get_player(GameState &state, const std::string &pid);
int player_count(const GameState &state);
bool add_player(GameState &state, const std::string &pid, int pos, int res);
bool remove_player(GameState &state, const std::string &pid);
std::vector<std::string> sorted_ids(const GameState &state);
int cell_value(const GameState &state, int pos);
void set_cell(GameState &state, int pos, int value);
int collect_cell(GameState &state, int pos);
bool board_capacity_ok(int n);

Lines cmd_init(GameState &state, const Lines &tokens);
Lines cmd_seed(GameState &state, const Lines &tokens);
Lines cmd_add(GameState &state, const Lines &tokens);
Lines cmd_move(GameState &state, const Lines &tokens);
Lines cmd_act(GameState &state, const Lines &tokens);

Lines cmd_undo(GameState &state, const Lines &tokens);

Lines cmd_query(GameState &state, const Lines &tokens);
Lines cmd_cells(GameState &state, const Lines &tokens);
std::string board_line(const GameState &state);
std::string player_state_line(const Player &player);
int cell_at(const GameState &state, int pos);
std::vector<Player> active_players(const GameState &state);

Lines cmd_eval(GameState &state, const Lines &tokens);
Lines cmd_rank(GameState &state, const Lines &tokens);
int candidate_score(const GameState &state, const Player &player, int step, bool &feasible);

Lines cmd_stats(GameState &state, const Lines &tokens);

Lines dispatch(GameState &state, const Lines &tokens);
bool run_stream(const std::string &text, GameState &state);

#endif
