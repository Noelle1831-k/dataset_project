#ifndef CITY_SPRINT_APP_HPP
#define CITY_SPRINT_APP_HPP

#include <algorithm>
#include <cctype>
#include <climits>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

namespace city {

const int TRACK_LEN = 5000;
const int MAX_CAPACITY = 64;
const int MAX_NAME = 20;

struct Racer {
    int rid;
    std::string name;
    int speed;
    int handling;
    int stamina;
    int progress;
    bool finished;
    int finish_tick;
};

struct RaceState {
    int capacity;
    bool initialized;
    int elapsed;
    std::vector<Racer> racers;
};

struct HistoryEntry {
    std::string kind;
    RaceState snapshot;
};

namespace parser {
std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &text, int &value);
bool parseBounded(const std::string &text, int low, int high, int &value);
bool parseRacerId(const std::string &text, int &value);
bool requireCount(const std::vector<std::string> &tokens, std::size_t expected);
bool validName(const std::string &name);
}

namespace store {
RaceState newState();
void resetState(RaceState &state, int capacity);
Racer *findRacer(RaceState &state, int rid);
const Racer *findRacer(const RaceState &state, int rid);
std::string canAdd(RaceState &state, int rid);
void addRacer(RaceState &state, const Racer &racer);
bool removeRacer(RaceState &state, int rid);
RaceState copyState(const RaceState &state);
void restoreState(RaceState &state, const RaceState &snapshot);
}

namespace mutations {
std::string addRacer(RaceState &state, int rid, const std::string &name,
                     int speed, int handling, int stamina);
std::string deleteRacer(RaceState &state, int rid);
std::string stepRace(RaceState &state, int ticks);
}

class History {
public:
    void clear();
    void record(const RaceState &state, const std::string &kind);
    std::string undo(RaceState &state);
    std::size_t size() const;
    bool isEmpty() const;

private:
    std::vector<HistoryEntry> entries;
};

namespace query {
std::string racerLine(const Racer &racer);
void printRacer(const Racer &racer);
Racer *queryOne(RaceState &state, int rid);
std::vector<Racer> matchingRacers(const RaceState &state, int minimum);
int queryAll(const RaceState &state, int minimum);
}

namespace ranking {
bool rankLess(const Racer &left, const Racer &right);
std::vector<Racer> ranked(const RaceState &state);
int leaderId(const RaceState &state);
int finishedCount(const RaceState &state);
int bestProgress(const RaceState &state);
void printRank(const RaceState &state, int limit);
}

namespace analytics {
int averageProgress(int total, int count);
void printStats(const RaceState &state);
}

}

#endif
