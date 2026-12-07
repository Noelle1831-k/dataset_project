#pragma once
#include <algorithm>
#include <cctype>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Realm {
    int rid;
    std::string name;
    int terrain;
    int owner;
    int troops;
    int gold;
    int defense;
};

struct Snapshot {
    int turn;
    std::vector<Realm> realms;
};

struct Store {
    bool active;
    std::vector<Realm> realms;
    int turn;
    std::vector<Snapshot> history;

    Store();
    void reset();
    Realm *find(int rid);
    bool add(const Realm &realm);
    void remember();
    bool restore();
};

namespace parser {
int parse_int(const std::string &token);
int parse_terrain(const std::string &token);
std::string terrain_name(int index);
int terrain_factor(int index);
int parse_owner(const std::string &token);
bool valid_name(const std::string &name);
}

std::string init_game(Store &store, const std::vector<std::string> &args);
std::string add_realm(Store &store, const std::vector<std::string> &args);
std::string train(Store &store, const std::vector<std::string> &args);
std::string move_army(Store &store, const std::vector<std::string> &args);
std::string undo(Store &store, const std::vector<std::string> &args);

std::vector<std::string> list_realms(Store &store, const std::vector<std::string> &args);
std::vector<Realm *> find_owned(Store &store);
int score_of(const Realm &realm);
std::vector<std::string> rank(Store &store, const std::vector<std::string> &args);
Realm *leader(Store &store);
std::vector<std::string> stats(Store &store, const std::vector<std::string> &args);
