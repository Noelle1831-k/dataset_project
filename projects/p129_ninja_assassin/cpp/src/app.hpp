#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <utility>

constexpr int MAX_ID_LEN = 8;
constexpr int MAX_TILES = 100000;
constexpr int MAX_ENERGY = 1000;
constexpr int MAX_STEPS = 1000;
constexpr int MAX_REACH = 3;
constexpr int MAX_PRI = 5;
constexpr int MAX_ARMOR = 100;
constexpr int MAX_HISTORY = 64;

struct Target {
    std::string tid;
    int pos;
    int pri;
    int armor;
    bool alive;
};

struct Mission {
    int tiles;
    int max_energy;
    int energy;
    int pos;
    int noise;
    int combo;
    int kills;
    int score;
    std::vector<Target> targets;
    std::map<std::string, int> index;
};

struct Snapshot {
    int energy;
    int pos;
    int noise;
    int combo;
    int kills;
    int score;
    std::vector<Target> rows;
};

struct Frame {
    std::string verb;
    Snapshot snap;
};

struct Journal {
    std::vector<Frame> frames;
};

struct Command {
    bool has;
    std::string verb;
    std::vector<std::string> args;
};

struct MutationResult {
    bool ok;
    std::string err;
    std::string line;
};

// parser
std::vector<std::string> tokenize(const std::string &line);
bool isInt(const std::string &tok);
int parseInt10(const std::string &tok);
bool boundedInt(const std::string &tok, int lo, int hi, int &value);
bool validId(const std::string &tok);
bool parseCmd(const std::string &line, Command &cmd);
bool argCount(const std::vector<std::string> &args, int expected);

// store
Mission createMission(int tiles, int energy);
bool findTarget(const Mission &mission, const std::string &tid, int &slot);
void addTarget(Mission &mission, const Target &target);
std::vector<Target> aliveTargets(const Mission &mission);
std::vector<Target> deadTargets(const Mission &mission);
int targetValue(const Mission &mission, const Target &target);
Snapshot snapshot(const Mission &mission);
void restore(Mission &mission, const Snapshot &snap);

// mutations
MutationResult spawnTarget(Mission &mission, const std::string &tid, int pos, int pri, int armor);
MutationResult advance(Mission &mission, int steps, bool silent);
MutationResult strike(Mission &mission, const std::string &tid);

// history
void recordFrame(Journal &journal, const Mission &mission, const std::string &verb);
void discardFrame(Journal &journal);
bool rollback(Journal &journal, Mission &mission, std::string &verb);
std::string undoLine(const Mission &mission, const std::string &verb);
std::string historyLine(const Journal &journal);

// query
bool dispatchQuery(const Mission &mission, const std::string &sub, std::vector<std::string> &out);

// ranking
bool rankLines(const Mission &mission, int limit, std::vector<std::string> &out);
std::string rankSummary(const Mission &mission);

// analytics
int sumValue(const Mission &mission);
int sumArmor(const Mission &mission);
int meanValue(const Mission &mission, int count);
int medianPri(const Mission &mission, int count);
std::string statsLine(const Mission &mission);
std::string stateLine(const Mission &mission);

#endif
