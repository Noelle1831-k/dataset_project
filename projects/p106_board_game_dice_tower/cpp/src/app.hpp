#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

const long long MODULUS = 2147483647;
const long long MULTIPLIER = 48271;
const int MAX_ROLLS = 400;
const int MAX_HISTORY = 48;
const int MIN_SIDES = 2;
const int MAX_SIDES = 100;
const int MAX_DICE = 20;
const int MAX_LEVELS = 10;
const long long MAX_SEED = 1000000000;

struct Roll {
    int id;
    std::vector<int> faces;
    long long total;
};

struct Snapshot {
    std::string kind;
    int ref;
    int sides;
    int dice;
    int levels;
    long long rng;
    int nextId;
    int count;
};

struct State {
    int sides;
    int dice;
    int levels;
    long long seed;
    long long rng;
    std::vector<Roll> rolls;
    int nextId;
    std::vector<Snapshot> history;
    bool inited;
};

struct Stats {
    int rolls;
    int diceCount;
    long long total;
    long long mean;
    long long median;
    long long best;
    long long worst;
};

std::string trimText(const std::string &text);
std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &token, long long &value);
bool inRange(long long value, long long low, long long high);
bool parseArgs(const std::vector<std::string> &tokens, int wanted, std::vector<long long> &values);
std::string configError(long long sides, long long dice, long long levels);

long long nextRng(State &state);
State makeStore(int sides, int dice, int levels, long long seed);
Roll addRoll(State &state, const std::vector<int> &faces);
Roll *findRoll(State &state, long long rollId);
bool isFull(const State &state);
void applyConfig(State &state, int sides, int dice, int levels);

std::vector<int> rollFaces(State &state, int count);
std::vector<std::string> cmdInit(State &state, const std::vector<long long> &values, bool ok);
std::vector<std::string> cmdConfig(State &state, const std::vector<long long> &values, bool ok);
std::vector<std::string> cmdDrop(State &state, const std::vector<std::string> &tokens);

void pushHistory(State &state, const std::string &kind, int ref);
bool undo(State &state, Snapshot &snapshot);

std::string formatRoll(const Roll &roll);
std::vector<std::string> cmdQuery(State &state, const std::vector<std::string> &tokens);
std::vector<std::string> cmdList(State &state, const std::vector<std::string> &tokens);

std::vector<std::string> cmdRank(State &state, const std::vector<std::string> &tokens);

Stats summarize(const State &state);
std::string distribution(const State &state);
std::vector<std::string> cmdStats(const State &state);
std::vector<std::string> cmdState(const State &state);

std::vector<std::string> dispatch(State &state, const std::vector<std::string> &tokens);
std::vector<std::string> runLines(std::vector<std::string> &lines, State &state);

#endif
