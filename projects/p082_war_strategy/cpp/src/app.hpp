#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <string>
#include <vector>

const int MAX_TERRITORIES = 64;
const int HISTORY_LIMIT = 64;
const int RECRUIT_COST = 5;
const int DEVELOP_BASE = 40;
const int MAX_LEVEL = 3;
const int ATTACK_POWER = 3;
const int DEFENCE_POWER = 2;
const int FORTIFICATION = 10;
const int NEUTRAL_GROWTH = 2;

struct Territory {
    int owner;
    int garrison;
    int level;
    int value;
};

struct Snapshot {
    int gold;
    int turn;
    std::string name;
    std::vector<Territory> cells;
};

struct Game {
    int n;
    int gold;
    int turn;
    std::vector<Territory> terr;
    std::vector<Snapshot> history;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int_strict(const std::string &token, int &out);
bool in_range(int value, int low, int high);
bool arg_numbers(const std::vector<std::string> &tokens, int count,
                 std::vector<int> &out, std::string &code);
std::string error_line(const std::string &code);
std::string ok_line(const std::string &text);

Territory make_territory(int index);
Game init_game(int count, int gold);
bool valid_tid(const Game &game, int tid);
bool adjacent(const Game &game, int left, int right);
Snapshot snapshot_of(const Game &game, const std::string &name);
void restore(Game &game, const Snapshot &saved);
int owned_count(const Game &game);
int owned_sum(const Game &game, int field);

void record(Game &game, const std::string &name);
int depth(const Game &game);
bool undo(Game &game, std::string &name);
void clear(Game &game);

std::string recruit(Game &game, int tid, int units);
std::string develop(Game &game, int tid);
std::string move_army(Game &game, int src, int dst, int units);
std::string attack(Game &game, int src, int dst, int units);
std::string step(Game &game);

std::string state_text(const Game &game, int tid);
std::vector<std::string> owner_lines(const Game &game, int owner);
int territory_score(const Territory &territory);
std::vector<std::string> rank_lines(const Game &game, int limit);
int income_of(const Game &game);
std::string stats_text(const Game &game);
int score_value(const Game &game);
std::string report_line(const Game &game);
