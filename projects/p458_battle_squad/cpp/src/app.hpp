#ifndef P458_APP_HPP
#define P458_APP_HPP

#include <string>
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <algorithm>
#include <sstream>

const int ROSTER_CAP = 32;
const int SQUAD_CAP = 5;

struct Unit {
    int uid;
    std::string role;
    int power;
    int armor;
    int hp;
    bool deployed;
    Unit();
    Unit(int id, const std::string &kind, int atk, int def, int life);
};

struct State {
    std::vector<Unit> units;
};

struct HistoryEntry {
    std::string kind;
    int uid;
    std::string role;
    int power;
    int armor;
    int hp;
    bool deployed;
};

struct History {
    std::vector<HistoryEntry> entries;
};

struct BattleResult {
    bool valid;
    bool win;
    int rounds;
    int remaining;
};

int split_line(const std::string &line, std::vector<std::string> &tokens);
bool parse_integer(const std::string &token, int low, int high, int &value);
bool parse_role(const std::string &token, std::string &role);
std::string parse_command(const std::string &token);
bool is_all(const std::string &token);

State create_state();
void clear_state(State &state);
Unit *find_unit(State &state, int uid);
bool add_unit(State &state, const Unit &unit);
bool remove_unit(State &state, int uid, Unit &removed);
Unit *restore_unit(State &state, const Unit &unit);
int deployed_count(const State &state);

bool recruit_unit(State &state, int uid, const std::string &role, int power, int armor, int hp,
                  Unit &created, std::string &error);
bool dismiss_unit(State &state, int uid, Unit &snapshot, std::string &error);
bool deploy_unit(State &state, int uid, int &active, std::string &error);

void record_recruit(History &history, int uid);
void record_dismiss(History &history, const Unit &unit);
void record_deploy(History &history, int uid);
bool undo_action(History &history, State &state, std::string &kind, int &uid);
void clear_history(History &history);

void filtered_units(State &state, const std::string &role, bool use_role, int min_power,
                    std::vector<Unit *> &result);
std::vector<Unit *> deployed_units(State &state);
int count_role(State &state, const std::string &role);

int unit_score(const Unit &unit);
std::vector<Unit *> rank_rows(State &state, int limit, const std::string &role,
                              bool use_role, int min_power);

std::string stats_line(State &state);
BattleResult battle(State &state, int enemy_power, int enemy_armor, int enemy_hp);

#endif
