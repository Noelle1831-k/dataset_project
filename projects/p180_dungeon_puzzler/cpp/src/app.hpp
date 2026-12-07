#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

const int HISTORY_LIMIT = 256;

struct Puzzle {
    int pid;
    int room;
    string kind;
    int difficulty;
    int reward;
    int hints;
    int solved;
};

struct Snapshot {
    int rooms;
    int gold;
    int score;
    int moves;
    int room;
    int seq;
    bool ready;
    vector<Puzzle> rows;
};

struct Store {
    int rooms;
    int gold;
    int score;
    int moves;
    int room;
    int seq;
    bool ready;
    vector<Puzzle> puzzles;
    map<int, int> index;

    Store();
    void reset(int roomsValue, int goldValue);
    int add(int roomValue, const string &kind, int difficulty, int rewardValue);
    Puzzle *find(int pid);
    vector<Puzzle> unsolved();
    Snapshot snapshot();
    void restore(const Snapshot &snap);
};

struct History {
    vector<Snapshot> stack;
    vector<string> journal;

    void clear();
    int size();
    void push(const string &label, const Snapshot &snap);
    bool pop(Snapshot &out);
    vector<string> labels();
};

vector<string> tokens(const string &line);
bool to_int(const string &text, int &value);
bool to_int_range(const string &text, int low, int high, int &value);
bool is_kind(const string &text);
bool parse_room(const string &text, int rooms, int &value);
bool arity(const vector<string> &tok, size_t expected);

int puzzle_metric(const Puzzle &puzzle);
vector<string> undo_command(Store &store, History &hist);
vector<string> do_init(Store &store, History &hist, const vector<string> &tok);
vector<string> do_add(Store &store, History &hist, const vector<string> &tok);
vector<string> do_hint(Store &store, History &hist, const vector<string> &tok);
vector<string> do_solve(Store &store, History &hist, const vector<string> &tok);
vector<string> do_move(Store &store, History &hist, const vector<string> &tok);
vector<string> do_query(Store &store, const vector<string> &tok);
vector<string> do_rank(Store &store, const vector<string> &tok);
vector<string> do_stats(Store &store);
vector<string> do_state(Store &store, History &hist);

#endif
