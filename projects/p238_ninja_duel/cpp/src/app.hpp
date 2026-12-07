#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

namespace duel {

const int MAX_HP = 100;
const int MAX_STAMINA = 60;
const int MAX_ATK = 50;
const int MAX_NINJAS = 64;
const int MAX_DUELS = 8;
const int GRID = 9;
const int HISTORY_DEPTH = 128;
const long long INT_LIMIT = 1000000000LL;

const int ST_WIND = 0;
const int ST_WATER = 1;
const int ST_FIRE = 2;
const int ST_SHADOW = 3;

struct Ninja {
    std::string nid;
    int duel;
    int hp;
    int stamina;
    int atk;
    int stance;
    int x;
    int y;
    int seq;
};

struct Snapshot {
    std::map<std::string, Ninja> ninjas;
    int seq;
    int strikes;
    int dmg_sum;
    int duels;
};

struct Store {
    int duels;
    std::map<std::string, Ninja> ninjas;
    int seq;
    int strikes;
    int dmg_sum;
};

struct History {
    std::vector<Snapshot> stack;
};

const char *stance_name(int stance);
int stance_from_token(const std::string &tok);
int stance_bonus(int stance);
int stance_score(int stance);

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &tok, long long *out);
bool parse_duel(const std::string &tok, int count, int *out);
bool valid_id(const std::string &tok);
std::string upper_cmd(const std::string &tok);

void init_duels(Store &st, int count);
Ninja *find_ninja(Store &st, const std::string &nid);
void add_ninja(Store &st, const Ninja &n);
Snapshot snapshot(const Store &st);
void restore(Store &st, const Snapshot &snap);
int count_ninjas(const Store &st);

void record_snapshot(History &hist, const Store &st);
bool undo_last(History &hist, Store &st);
int history_depth(const History &hist);
void history_clear(History &hist);
std::string handle_undo(Store &st, History &hist);

std::string do_spawn(Store &st, History &hist, const std::vector<std::string> &args);
std::string do_move(Store &st, History &hist, const std::vector<std::string> &args);
std::string do_strike(Store &st, History &hist, const std::vector<std::string> &args);
std::string do_reset(Store &st, History &hist);

std::vector<const Ninja *> living_in_duel(const Store &st, int duel);
std::string handle_state(Store &st, const std::vector<std::string> &args);

int score_ninja(const Ninja &n);
std::string handle_top(Store &st, const std::vector<std::string> &args);

int int_mean(int total, int count);
std::string handle_stats(const Store &st, const History &hist);

std::string handle_init(Store &st, History &hist, const std::vector<std::string> &args);
std::string dispatch(Store &st, History &hist, const std::string &cmd,
                     const std::vector<std::string> &args);

}

#endif
