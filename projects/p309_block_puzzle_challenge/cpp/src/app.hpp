#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

const int GRID_MIN = 6;
const int GRID_MAX = 10;
const int MAX_HISTORY = 1024;
const int MAX_ABS_INT = 1000000000;
const int PIECE_TOTAL = 9;

struct ScoreEntry {
    int game;
    int score;
    int steps;
};

struct HistoryEntry {
    int size;
    int cells[GRID_MAX * GRID_MAX];
    int score;
    int steps;
    int seq_pos;
    bool active;
    int lb_len;
};

struct State {
    int size;
    int grid[GRID_MAX][GRID_MAX];
    int score;
    int steps;
    int seq_pos;
    int game_id;
    int game_counter;
    bool active;
    bool has_game;
    int offset;
    std::vector<HistoryEntry> history;
    std::vector<ScoreEntry> leaderboard;
};

struct Command {
    std::string name;
    std::vector<std::string> args;
    bool empty;
};

struct ClearResult {
    std::vector<int> rows;
    std::vector<int> cols;
    int removed;
};

extern const char *PIECE_NAMES[PIECE_TOTAL];
extern const int PIECE_LENGTHS[PIECE_TOTAL];
extern const int PIECE_CELLS[PIECE_TOTAL][4][2];

std::vector<std::string> split_tokens(const std::string &line);
bool parse_int(const std::string &token, int &value);
Command read_command(const std::string &line);
State new_state();
void begin_game(State &state, int size);
int offer_index(const State &state, int slot);
int count_filled(const State &state);
const char *piece_name(int index);
void piece_span(int index, int &height, int &width);
void finish_game(State &state);
std::vector<std::string> cmd_init(State &state, const std::vector<std::string> &args);
std::vector<std::string> cmd_offer(State &state, const std::vector<std::string> &args);
ClearResult clear_lines(State &state);
std::vector<std::string> cmd_place(State &state, const std::vector<std::string> &args);
void take_snapshot(State &state);
void restore(State &state, const HistoryEntry &entry);
std::vector<std::string> cmd_undo(State &state, const std::vector<std::string> &args);
std::string mask_line(const State &state, int row);
std::vector<std::string> cmd_state(State &state, const std::vector<std::string> &args);
std::vector<std::string> cmd_cell(State &state, const std::vector<std::string> &args);
std::vector<ScoreEntry> ranked_entries(const State &state);
std::vector<std::string> cmd_scores(State &state, const std::vector<std::string> &args);
std::vector<std::string> cmd_stats(State &state, const std::vector<std::string> &args);

#endif
