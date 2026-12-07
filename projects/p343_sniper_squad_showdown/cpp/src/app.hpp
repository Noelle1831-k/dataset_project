#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <iostream>
#include <vector>
#include <algorithm>

struct Sniper {
    std::string id;
    std::string rifle;
    std::string target;
    std::string approach;
    std::string status;
    int skill;
    int x;
    int y;
    int ammo;
    int kills;
    int misses;
    int score;
    int prep;
    int prep0;
    bool planned;
};

struct Target {
    std::string id;
    std::string state;
    int x;
    int y;
    int value;
    int armor;
};

struct State {
    std::string mission;
    std::string status;
    int difficulty;
    int tickLimit;
    int tick;
    int alert;
    std::vector<Sniper> snipers;
    std::vector<Target> targets;
};

constexpr int MAX_SNIPERS = 24;
constexpr int MAX_TARGETS = 32;
constexpr int ALERT_LIMIT = 12;
constexpr int MAX_HISTORY = 64;

namespace parser {
std::vector<std::string> tokenize(const std::string &line);
bool parseSigned(const std::string &text, long long &value);
bool parseRange(const std::string &text, int low, int high, int &value);
bool isIdent(const std::string &text);
bool isMission(const std::string &text);
bool inSet(const std::string &text, const std::vector<std::string> &allowed);
}

namespace store {
State newState();
Sniper makeSniper(const std::string &sid, int skill, const std::string &rifle, int x, int y);
Target makeTarget(const std::string &tid, int x, int y, int value, int armor);
Sniper *findSniper(State &state, const std::string &sid);
Target *findTarget(State &state, const std::string &tid);
bool addSniper(State &state, const Sniper &record);
bool addTarget(State &state, const Target &record);
int countTargets(const State &state, const std::string &wanted);
int riflePrep(const std::string &rifle);
int rifleAcc(const std::string &rifle);
}

namespace mutations {
std::vector<std::string> cmdInit(State &state, const std::vector<std::string> &toks);
std::vector<std::string> cmdRecruit(State &state, const std::vector<std::string> &toks);
std::vector<std::string> cmdTarget(State &state, const std::vector<std::string> &toks);
std::vector<std::string> cmdPlan(State &state, const std::vector<std::string> &toks);
std::vector<std::string> cmdStep(State &state, const std::vector<std::string> &toks);
int distanceBetween(const Sniper &sniper, const Target &target);
int computePrep(const Sniper &sniper, const Target &target, const std::string &approach);
void clearPlans(State &state);
void resolveShot(State &state, Sniper &sniper, std::vector<std::string> &out);
void checkMission(State &state, std::vector<std::string> &out);
}

namespace history {
void push(State &state, std::vector<State> &stack);
std::vector<std::string> cmdUndo(State &state, const std::vector<std::string> &toks, std::vector<State> &stack);
bool isMutating(const std::string &command);
}

namespace query {
std::vector<std::string> querySnipers(const State &state);
std::vector<std::string> queryTargets(const State &state);
std::vector<std::string> queryFind(State &state, const std::vector<std::string> &toks);
std::vector<std::string> queryState(const State &state);
std::vector<std::string> dispatch(State &state, const std::vector<std::string> &toks);
}

namespace ranking {
bool comesFirst(const Sniper *a, const Sniper *b);
std::vector<const Sniper *> ordered(const State &state);
std::string leader(const State &state);
std::vector<std::string> queryRank(State &state, const std::vector<std::string> &toks);
}

namespace analytics {
struct Agg {
    int shots;
    int kills;
    int misses;
    int accuracy;
    int score;
    int value;
    int mean;
    int median;
    int best;
};

int medianOf(std::vector<int> values);
int maxOf(const std::vector<int> &values);
Agg collapse(const State &state);
std::vector<std::string> queryStats(const State &state);
}
