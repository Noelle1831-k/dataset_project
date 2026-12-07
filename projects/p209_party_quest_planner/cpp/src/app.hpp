#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

const int MAX_MEMBERS = 64;
const int MAX_QUESTS = 64;
const int MAX_TEAM = 6;
const int MAX_HISTORY = 32;
const int MAX_ID = 1000000;
const int MAX_POWER = 1000;
const int MAX_DIFFICULTY = 100;
const int MAX_DEADLINE = 1000000;
const int MAX_TICKS = 1000;
const long INT_LIMIT = 1000000000L;

const char *const OPEN_STATUS = "OPEN";
const char *const DONE_STATUS = "DONE";
const char *const OVERDUE_STATUS = "OVERDUE";

extern const char *ROLES[4];

struct Member {
    int id;
    std::string name;
    std::string role;
    int power;
    int quest;
};

struct Quest {
    int id;
    std::string name;
    int diff;
    int deadline;
    std::string tag;
    std::string status;
    int work;
    std::vector<int> team;
    bool warned;
    int doneTick;
};

struct State {
    int tick;
    int alerts;
    std::map<int, Member> members;
    std::map<int, Quest> quests;
    State();
    void reset();
};

struct History {
    std::vector<State> stack;
    void push(const State &state);
    bool undo(State &state);
};

struct EvalInfo {
    int score;
    int power;
    int roles;
    int need;
    std::string hint;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &text, long &value);
bool validName(const std::string &text);
bool validTag(const std::string &text);
int roleIndex(const std::string &text);
bool inRange(long value, long low, long high);

int teamPower(const State &state, const Quest &quest);
int roleCoverage(const State &state, const Quest &quest);
void releaseTeam(State &state, Quest &quest);

std::vector<std::string> cmdMember(State &state, History &hist,
                                   const std::vector<std::string> &tokens);
std::vector<std::string> cmdQuest(State &state, History &hist,
                                  const std::vector<std::string> &tokens);
std::vector<std::string> cmdAssign(State &state, History &hist,
                                   const std::vector<std::string> &tokens);
std::vector<std::string> cmdTick(State &state, History &hist,
                                 const std::vector<std::string> &tokens);

std::vector<std::string> cmdUndo(State &state, History &hist,
                                 const std::vector<std::string> &tokens);

std::vector<std::string> cmdList(State &state, History &hist,
                                 const std::vector<std::string> &tokens);

EvalInfo evalQuest(const State &state, const Quest &quest);
std::vector<std::string> cmdEval(State &state, History &hist,
                                 const std::vector<std::string> &tokens);
std::vector<std::string> cmdRank(State &state, History &hist,
                                 const std::vector<std::string> &tokens);

std::vector<std::string> cmdStats(State &state, History &hist,
                                  const std::vector<std::string> &tokens);

#endif
