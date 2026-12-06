#pragma once

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstddef>
#include <cstdint>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

const int MAX_EXP = 256;
const int MAX_TRIALS = 4096;
const int MAX_HISTORY = 8192;
const long long MAX_BUDGET = 1000000000;
const long long LOW_CUT = 2500;
const long long HIGH_CUT = 7500;

extern const char *const STATE_NAMES[3];

struct Experiment {
    int eid;
    std::string field;
    long long budget;
    long long spent;
    long long yield_sum;
    int difficulty;
    int trial_count;
    int state;
    bool alive;
};

struct Trial {
    int tid;
    int eid;
    long long cost;
    long long score;
    bool alive;
};

struct Store {
    std::vector<Experiment> exps;
    std::vector<Trial> trials;
    std::map<int, size_t> exp_index;
    std::map<int, size_t> trial_index;
    long long exp_seq;
};

struct HistEntry {
    int kind;
    int eid;
    int tid;
    int prev;
};

struct History {
    std::vector<HistEntry> entries;
};

/* parser.cpp */
std::vector<std::string> split_ws(const std::string &line);
bool parse_int(const std::string &tok, long long &out);
bool parse_positive(const std::string &tok, long long &out);
bool parse_nonneg(const std::string &tok, long long &out);
bool valid_field(const std::string &tok);
int parse_state(const std::string &tok);

/* store.cpp */
void store_init(Store &st);
void store_reset(Store &st);
Experiment *store_get_exp(Store &st, int eid);
const char *store_add_exp(Store &st, int eid, const std::string &field,
                          long long budget, int difficulty);
const char *store_add_trial(Store &st, int tid, int eid, long long cost, long long score);
bool store_remove_exp(Store &st, int eid);
bool store_remove_trial(Store &st, int tid);

/* history.cpp */
void history_clear(History &h);
void history_push(History &h, const HistEntry &e);
int history_undo(Store &st, History &h, int n);
void cmd_undo(Store &st, History &h, const std::vector<std::string> &parts,
              std::vector<std::string> &out);

/* mutations.cpp */
void cmd_add_exp(Store &st, History &h, const std::vector<std::string> &parts,
                 std::vector<std::string> &out);
void cmd_add_trial(Store &st, History &h, const std::vector<std::string> &parts,
                   std::vector<std::string> &out);
void cmd_set_state(Store &st, History &h, const std::vector<std::string> &parts,
                   std::vector<std::string> &out);
void cmd_reset(Store &st, History &h, std::vector<std::string> &out);

/* query.cpp */
void cmd_list_exp(Store &st, const std::vector<std::string> &parts,
                  std::vector<std::string> &out);

/* ranking.cpp */
void cmd_top_exp(Store &st, const std::vector<std::string> &parts,
                 std::vector<std::string> &out);

/* analytics.cpp */
void cmd_stats(Store &st, const std::vector<std::string> &parts,
               std::vector<std::string> &out);

/* main.cpp */
int run_cli();
