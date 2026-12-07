#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Target {
    int id;
    std::string name;
    int defense;
    int loot;
    int food;
    bool conquered;
};

struct Kingdom {
    int gold;
    int food;
    int wood;
    int tick;
    int farm;
    int mine;
    int barracks;
    int wall;
    int infantry;
    int archer;
    int cavalry;
    std::vector<Target> targets;
    bool initialized;
};

struct History {
    std::vector<Kingdom> items;
};

extern const char *BUILD_NAMES[4];
extern const int BUILD_GOLD[4];
extern const int BUILD_WOOD[4];
extern const char *UNIT_NAMES[3];
extern const int UNIT_GOLD[3];
extern const int UNIT_FOOD[3];
extern const int UNIT_POWER[3];
extern const int TARGET_COUNT;

std::string trim(const std::string &text);
std::vector<std::string> tokenize(const std::string &line);
bool is_unsigned(const std::string &token);
bool parse_int(const std::string &token, int low, int high, int &value);
std::string parse_command(const std::string &token);
std::string lower_token(const std::string &token);

void kingdom_init(Kingdom &k);
void kingdom_clear(Kingdom &k);
void kingdom_reset(Kingdom &k, int gold, int food, int wood);
int build_index(const std::string &kind);
int unit_index(const std::string &unit);
int army_total(const Kingdom &k);
int army_cap(const Kingdom &k);
int combat_power(const Kingdom &k);
int wall_defense(const Kingdom &k);
int building_total(const Kingdom &k);
int conquered_total(const Kingdom &k);
Target *find_target(Kingdom &k, int target_id);

void history_push(History &h, const Kingdom &k);
int history_depth(const History &h);
int history_undo(History &h, Kingdom &k, int steps);

int remove_units(Kingdom &k, int casualties);
std::vector<std::string> mutations_build(Kingdom &k, History &h, int kind, int count);
std::vector<std::string> mutations_train(Kingdom &k, History &h, int unit, int count);
std::vector<std::string> mutations_tick(Kingdom &k, History &h, int ticks);
std::vector<std::string> mutations_raid(Kingdom &k, History &h, int target_id);

std::vector<std::string> query_dispatch(Kingdom &k, const std::vector<std::string> &parts);

int target_score(const Target &target);
std::vector<std::string> ranking_rank(const Kingdom &k, int limit);

std::vector<int> free_defenses(const Kingdom &k);
int mean_defense(const std::vector<int> &values);
int median_defense(std::vector<int> values);
std::vector<std::string> analytics_stats(const Kingdom &k);

#endif
