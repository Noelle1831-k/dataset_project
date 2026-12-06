#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <queue>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Snapshot {
    int rows = 0;
    int cols = 0;
    bool initialized = false;
    vector<vector<int>> board;
    int score = 0;
    int moves = 0;
    int adds = 0;
    int links = 0;
};

struct Game {
    int rows = 0;
    int cols = 0;
    bool initialized = false;
    vector<vector<int>> board;
    int score = 0;
    int moves = 0;
    int adds = 0;
    int links = 0;
    vector<Snapshot> history;
};

struct Candidate {
    int r1 = 0;
    int c1 = 0;
    int r2 = 0;
    int c2 = 0;
    int color = 0;
    int steps = 0;
    int gain = 0;
};

bool tokenize_line(const string &raw, vector<string> &tokens);
bool parse_int_token(const string &token, int &value);
bool parse_numbers(const vector<string> &tokens, size_t count, vector<int> &values);
bool has_args(const vector<string> &tokens, size_t count);
bool is_color(int value);
string to_upper(const string &text);
string fail_code(const string &code);

Game create_game();
void reset_game(Game &game, int rows, int cols);
bool inside(const Game &game, int row, int col);
int get_cell(const Game &game, int row, int col);
void set_cell(Game &game, int row, int col, int value);
int filled_count(const Game &game);
int empty_count(const Game &game);
map<int, int> color_counts(const Game &game);
Snapshot make_snapshot(const Game &game);
void restore_snapshot(Game &game, const Snapshot &snap);

size_t history_pending(const Game &game);
void history_record(Game &game);
string history_undo(Game &game, const vector<string> &tokens);

string init_game(Game &game, const vector<string> &tokens);
string add_block(Game &game, const vector<string> &tokens);
int shortest_path(const Game &game, int r1, int c1, int r2, int c2);
string link_blocks(Game &game, const vector<string> &tokens);

string query_cell(const Game &game, const vector<string> &tokens);
string query_color(const Game &game, const vector<string> &tokens);
string handle_query(const Game &game, const vector<string> &tokens);

vector<Candidate> collect_candidates(const Game &game);
vector<string> rank_links(const Game &game, const vector<string> &tokens);
vector<string> stats_lines(const Game &game);
vector<string> handle_stats(const Game &game, const vector<string> &tokens);

#endif
