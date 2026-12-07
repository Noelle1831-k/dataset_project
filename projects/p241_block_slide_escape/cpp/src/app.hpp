#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>
#include <map>

using namespace std;

struct Block {
    int r;
    int c;
    int w;
    int h;
};

struct CoreState {
    int level;
    int rows;
    int cols;
    int pr;
    int pc;
    int er;
    int ec;
    int status;
    int moves;
    int slides;
    int ticks;
    int run_id;
    map<string, Block> blocks;
};

struct Record {
    int run;
    int level;
    int moves;
    int slides;
    int actions;
};

struct Stats {
    int runs;
    int escaped;
    int moves;
    int slides;
    int undos;
    int failed;
};

struct State {
    CoreState core;
    int next_run;
    vector<CoreState> history;
    vector<Record> records;
    Stats stats;
};

struct Parsed {
    string command;
    vector<string> args;
};

vector<string> split_line(const string &line);
bool parse_int(const string &text, int low, int high, int &value);
bool parse_id(const string &text, string &value);
bool parse_dir(const string &text, int &dr, int &dc);
bool route_line(const vector<string> &parts, Parsed &out);

State make_state();
bool load_level(int level, int &rows, int &cols, int &er, int &ec,
                map<string, Block> &blocks);
void reset_state(State &state, int level);
bool in_bounds(const State &state, int r, int c);
bool block_at(const State &state, int r, int c, string &bid);
bool rect_free(const State &state, int r, int c, int w, int h,
               const string *ignore, bool avoid_player);
CoreState snapshot_core(const State &state);
void restore_core(State &state, const CoreState &snap);

void push_snapshot(State &state);
bool undo(State &state, int count);

string add_block(State &state, const string &bid, int r, int c, int w, int h);
string delete_block(State &state, const string &bid);
string slide_block(State &state, const string &bid, int dr, int dc, int steps);
string move_player(State &state, int dr, int dc);

string state_summary(const State &state);
bool block_info(const State &state, const string &bid, string &line);
string cell_info(const State &state, int r, int c);

bool record_escape(State &state);
vector<string> rank_records(const State &state, int top);

int completed_actions(const State &state);
int mean_actions(const State &state);
int best_actions(const State &state);
string stats_line(const State &state);

#endif
