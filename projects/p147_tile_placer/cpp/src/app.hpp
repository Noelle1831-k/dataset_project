#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <climits>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

const int BOARD_SIZE = 7;
const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

struct Cell {
    int r;
    int c;
    char tile;
};

struct Action {
    char kind;
    int pid;
    int r;
    int c;
    char tile;
    int delta;
};

struct Store {
    int n_players;
    vector<vector<char> > grid;
    vector<vector<int> > owners;
    vector<int> scores;
    vector<int> counts;
    int played;
    int undone;
    vector<Action> history;

    Store();
    void reset(int n);
    bool in_range(int r, int c) const;
    char cell(int r, int c) const;
    int owner(int r, int c) const;
    bool valid_pid(int pid) const;
    void set_cell(int r, int c, char tile, int pid);
    void clear_cell(int r, int c);
    void bump(int pid, int delta);
    int total_tiles() const;
    int best_score() const;
    int score_sum() const;
    string cmd_init(const vector<string> &args);
    vector<Cell> cells_of(int pid) const;
};

vector<string> tokenize(const string &line);
bool parse_int(const string &text, int &out);
int parse_pid(const string &text);
int parse_range(const string &text, int lo, int hi);
bool parse_coord_pair(const string &rtext, const string &ctext, int &r, int &c);
bool parse_cell(const string &text, int &r, int &c);
bool parse_tile(const string &text, char &tile, int &value);

string cmd_place(Store &st, const vector<string> &args);
string cmd_remove(Store &st, const vector<string> &args);

void record_place(Store &st, int pid, int r, int c, char tile, int gain);
void record_remove(Store &st, int pid, int r, int c, char tile, int delta);
int history_depth(const Store &st);
string undo_last(Store &st);
string cmd_undo(Store &st, const vector<string> &args);

string cmd_query(Store &st, const vector<string> &args);
string cmd_state(Store &st, const vector<string> &args);
void scan_component(const Store &st, int r, int c, vector<vector<bool> > &visited,
                    vector<pair<int, int> > &found);

void build_mask(const Store &st, int pid, char letter, bool use_letter,
                vector<vector<bool> > &mask);
int component_size(const Store &st, int r, int c);
vector<vector<pair<int, int> > > components_of(const Store &st, int pid);
int pattern_points(int size, int value);
string pattern_name(int size);
string cmd_pattern(Store &st, const vector<string> &args);
string cmd_rank(Store &st, const vector<string> &args);

int run_through(const Store &st, int r, int c, char tile, int dr, int dc);
int place_gain(const Store &st, int r, int c, char tile, int value);
int trunc_div(int num, int den);
string cmd_stats(Store &st, const vector<string> &args);

#endif
