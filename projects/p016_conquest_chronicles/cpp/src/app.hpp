#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <iostream>
#include <string>
#include <vector>

const int MAX_ITEMS = 32;
const int MAX_HISTORY = 64;

struct Territory {
    int id;
    std::string name;
    int terrain;
    int power;
    int loyalty;
};

struct Snapshot {
    int gold;
    int food;
    std::vector<Territory> items;
};

struct Store {
    int gold;
    int food;
    std::vector<Territory> items;
    std::vector<Snapshot> history;

    Store(int gold_value = 0, int food_value = 0);
    Territory *find(int id);
    void add(const Territory &item);
    bool remove(int id);
    int count() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &state);
};

namespace parser {
std::vector<std::string> split(const std::string &line);
bool parse_int(const std::string &text, int *output);
bool parse_nonneg(const std::string &text, int *output);
bool valid_name(const std::string &text);
int terrain_id(const std::string &text);
std::string terrain_name(int terrain);
int score_bonus(int terrain);
int attack_bonus(int terrain);
int defense_bonus(int terrain);
int territory_score(int power, int loyalty, int terrain);
void error(const char *code);
}

namespace history {
void record(Store &store);
int undo(Store &store, int steps);
int size(const Store &store);
}

namespace mutations {
void add(Store &store, const std::vector<std::string> &tokens);
void train(Store &store, const std::vector<std::string> &tokens);
void attack(Store &store, const std::vector<std::string> &tokens);
void raze(Store &store, const std::vector<std::string> &tokens);
}

namespace query {
void run(Store &store, const std::vector<std::string> &tokens);
}

namespace ranking {
void run(Store &store, const std::vector<std::string> &tokens);
}

namespace analytics {
void run(Store &store, const std::vector<std::string> &tokens);
}

#endif
