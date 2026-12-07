#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

const int MAX_TERRITORIES = 200;
const int MAX_EMPIRES = 64;
const int MAX_TROOPS = 999;
const int NEUTRAL = -1;
const int HISTORY_CAPACITY = 512;

struct Territory {
    int tid;
    int terrain;
    int owner;
    int troops;
    int income;
    int defense;
    std::vector<int> neighbors;
    Territory();
    Territory(int id, int kind, int men, int gain);
};

struct Empire {
    std::string name;
    long long gold;
    Empire();
    Empire(const std::string &label);
};

struct Snapshot {
    int count;
    int empire_count;
    int tick;
    std::vector<int> troops;
    std::vector<int> owners;
    std::vector<long long> gold;
};

struct Game {
    bool ready;
    int count;
    int tick;
    std::vector<Territory> territories;
    std::vector<Empire> empires;
    std::vector<Snapshot> history;
    Game();
    void reset(int size);
    int find_empire(const std::string &name) const;
    int create_empire(const std::string &name);
    int owned_count(int owner) const;
    int owned_troops(int owner) const;
    int owned_income(int owner) const;
};

struct Census {
    int owned;
    int neutral;
    int water;
};

bool tokenize(const std::string &line, std::vector<std::string> &tokens);
bool parse_int(const std::string &text, int &value);
bool valid_empire_name(const std::string &text);
std::string terrain_name(int code);
int defense_bonus(int code);
int clamp_int(int value, int low, int high);
bool adjacent(const Game &game, int from_tid, int to_tid);

void history_clear(Game &game);
void history_push(Game &game);
bool history_undo(Game &game, int steps);

std::vector<std::string> init_command(Game &game, const std::vector<std::string> &args);
std::vector<std::string> claim_command(Game &game, const std::vector<std::string> &args);
std::vector<std::string> move_command(Game &game, const std::vector<std::string> &args);
std::vector<std::string> tick_command(Game &game, const std::vector<std::string> &args);
std::vector<std::string> undo_command(Game &game, const std::vector<std::string> &args);

std::string owner_label(const Game &game, int owner);
Census census(const Game &game);
std::vector<std::string> query_command(Game &game, const std::vector<std::string> &args);

std::vector<std::string> rank_command(Game &game, const std::vector<std::string> &args);

void terrain_histogram(const Game &game, int counts[5], int troop_sums[5]);
int median_of(std::vector<int> values);
std::vector<std::string> stats_command(Game &game, const std::vector<std::string> &args);

std::vector<std::string> handle(Game &game, const std::vector<std::string> &tokens);
void run();

#endif
