#pragma once

#include <cstdint>
#include <set>
#include <string>
#include <utility>
#include <vector>

constexpr int BOARD_MAX = 9;

struct Snapshot {
    int board[BOARD_MAX][BOARD_MAX];
    int score;
    int moves;
    int target;
    int level;
    int cleared;
    int moves_used;
    uint64_t refill_state;
    int last_combo;
    bool game_over;
};

struct History {
    Snapshot items[64];
    int count;
};

struct Game {
    int n;
    int colors;
    int board[BOARD_MAX][BOARD_MAX];
    int score;
    int moves;
    int target;
    int level;
    int cleared;
    int moves_used;
    uint64_t refill_state;
    int last_combo;
    bool game_over;
    History history;
};

struct MoveInfo {
    int combo;
    int blocks;
    int points;
    bool level_up;
};

struct Candidate {
    int gain;
    int r1;
    int c1;
    int r2;
    int c2;
};

std::vector<std::string> split_words(const std::string &line);
bool parse_int_strict(const std::string &text, int &value);
bool parse_ints(const std::vector<std::string> &args, int expected,
                std::vector<int> &values);
bool in_range(int value, int low, int high);
bool parse_best(const std::vector<std::string> &args, int &limit);

bool in_bounds(const Game &game, int row, int col);
void create_game(Game &game, int n, int colors, int moves, int target);
Snapshot snapshot_game(const Game &game);
void restore_game(Game &game, const Snapshot &saved);

std::set<std::pair<int, int>> find_matches(const int board[BOARD_MAX][BOARD_MAX],
                                           int n);
bool apply_move(Game &game, int r1, int c1, int r2, int c2, MoveInfo &info,
                std::string &err);

void history_record(Game &game, const Snapshot *saved);
bool history_undo(Game &game, Snapshot &restored);
bool can_undo(const Game &game);

bool query_row(const Game &game, int row, std::string &line);
bool query_col(const Game &game, int col, std::string &line);
bool query_cell(const Game &game, int row, int col, std::string &line);
int count_color(const Game &game, int color);
bool find_color(const Game &game, int color, std::vector<std::string> &lines);

int immediate_gain(const Game &game, int r1, int c1, int r2, int c2);
std::vector<Candidate> candidate_swaps(const Game &game);
void best_moves(const Game &game, int limit, std::vector<std::string> &lines);

std::vector<int> color_counts(const Game &game);
int mean_color(const Game &game, const std::vector<int> &counts, int total);
std::vector<std::string> report_stats(const Game &game);
