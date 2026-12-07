#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <iostream>

static constexpr long long MAX_INT = 1000000000LL;
static constexpr int MAX_POOL = 2048;

struct Player {
    std::string id;
    std::string name;
    std::string role;
    long long skill = 0;
    long long potential = 0;
    long long cost = 0;
    bool signedFlag = false;
};

struct Action {
    std::string action;
    Player player;
    long long budget = 0;
    long long skill = 0;
};

struct State {
    bool initialized = false;
    long long budget = 0;
    long long cap = 0;
    std::vector<Player> players;
    std::vector<Action> history;
};

struct Stats {
    long long available = 0;
    long long signedCount = 0;
    long long budget = 0;
    long long avgSkill = 0;
    long long avgPotential = 0;
    long long signedCost = 0;
    std::string topRole;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &token, long long &value);
bool parseNonNeg(const std::string &token, long long &value);
bool parsePositive(const std::string &token, long long &value);
bool tokenOk(const std::string &token);
bool hasArity(const std::vector<std::string> &parts, std::size_t expected);
std::vector<std::string> failure(const std::string &code);
std::string upperCommand(const std::string &token);

void stateReset(State &state, long long budget, long long cap);
Player *findPlayer(State &state, const std::string &pid);
int findPlayerIndex(State &state, const std::string &pid);
bool addPlayer(State &state, const Player &player);
bool removeAt(State &state, int index);
int rosterCount(const State &state);
Player clonePlayer(const Player &player);
std::vector<Player> unsignedPlayers(const State &state);
std::vector<Player> signedPlayers(const State &state);
std::map<std::string, long long> roleTotals(const State &state);

std::vector<std::string> handleInit(State &state, const std::vector<std::string> &parts);
std::vector<std::string> handleAdd(State &state, const std::vector<std::string> &parts);
std::vector<std::string> handleSign(State &state, const std::vector<std::string> &parts);
std::vector<std::string> handleRelease(State &state, const std::vector<std::string> &parts);
std::vector<std::string> handleTrain(State &state, const std::vector<std::string> &parts);

void recordAction(State &state, const std::string &action, const Player &player,
                  long long previousBudget, long long previousSkill);
std::vector<std::string> handleUndo(State &state, const std::vector<std::string> &parts);

bool matchesQuery(const Player &player, const std::string &role,
                  long long minimumSkill, long long maximumCost);
std::vector<std::string> handleQuery(State &state, const std::vector<std::string> &parts);

long long scoreOf(const Player &player);
std::vector<Player> rankPlayers(std::vector<Player> players, long long limit);
std::vector<std::string> handleRank(State &state, const std::vector<std::string> &parts);

Stats computeStats(const State &state);
std::string formatStats(const Stats &stats);
std::vector<std::string> handleStats(State &state, const std::vector<std::string> &parts);

#endif
