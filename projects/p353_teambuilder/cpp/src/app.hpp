#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int CAPACITY = 32;
const int MAX_BUDGET = 1000000;
const int MAX_HISTORY = 64;
const int TRAIN_FEE = 2;
const int MAX_UNITS = 20;
const int MAX_SKILL = 100;

struct Athlete {
    int id;
    std::string name;
    std::string role;
    int cost;
    int skill;
    int matches;
};

struct MatchEntry {
    int tick;
    int power;
    int defense;
    int ours;
    int theirs;
    std::string result;
    int points;
};

struct LogEntry {
    int seq;
    int tick;
    std::string cmd;
    std::string arg;
};

struct Snapshot {
    int budget;
    int tick;
    std::vector<Athlete> roster;
    std::vector<MatchEntry> matches;
    int logLen;
    std::string cmd;
    std::string arg;
};

struct State {
    int budget;
    int tick;
    std::vector<Athlete> roster;
    std::vector<MatchEntry> matches;
    std::vector<LogEntry> log;
    std::vector<Snapshot> history;
};

struct Summary {
    int wins;
    int draws;
    int losses;
    int points;
};

bool isRole(const std::string &tok);
bool isName(const std::string &tok);
int clampInt(int value, int lo, int hi);
std::vector<std::string> tokenize(const std::string &line);
bool parseBounded(const std::string &tok, int lo, int hi, int &out);

State makeState();
void resetState(State &state, int budget);
Athlete makeAthlete(int aid, const std::string &name, const std::string &role,
                    int cost, int skill);
Athlete *findAthlete(State &state, int aid);
bool addAthlete(State &state, const Athlete &athlete);
bool removeAthlete(State &state, int aid);
int rosterCount(const State &state);
int totalSkill(const State &state);
int totalSpent(const State &state);
std::vector<Athlete> cloneRoster(const State &state);
std::vector<MatchEntry> cloneMatches(const State &state);

void historyBegin(State &state, const std::string &cmd, const std::string &arg);
void historyCommit(State &state);
bool historyUndo(State &state, std::string &cmd, std::string &arg);
std::vector<std::string> logLines(const State &state);

int groupMean(const State &state, const std::vector<std::string> &roles);
int attackRating(const State &state);
int defenseRating(const State &state);
int athleteRating(const Athlete &athlete);
std::vector<Athlete> rankedAthletes(const State &state, int limit);
std::vector<std::string> rankLines(const State &state, int limit);
int topRating(const State &state);

Summary matchSummary(const State &state);
int medianSkill(const State &state);
int peakSkill(const State &state);
std::string statsLine(const State &state);

std::string athleteLine(const Athlete &athlete);
std::vector<std::string> listLines(const State &state,
                                   const std::vector<std::string> &args);
std::vector<std::string> showLines(const State &state,
                                   const std::vector<std::string> &args);

std::vector<std::string> cmdScout(State &state, const std::vector<std::string> &args);
int trainGain(int skill);
std::vector<std::string> cmdTrain(State &state, const std::vector<std::string> &args);
std::vector<std::string> cmdCut(State &state, const std::vector<std::string> &args);
std::vector<std::string> cmdMatch(State &state, const std::vector<std::string> &args);
std::vector<std::string> dispatch(State &state, const std::vector<std::string> &tokens);
