#ifndef APP_HPP
#define APP_HPP

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <string>
#include <vector>
#include <algorithm>

const int SIDE_HOME = 0;
const int SIDE_AWAY = 1;
const int MAX_INT_DIGITS = 12;
const int MAX_NAME_LEN = 16;

struct Event {
    int seq;
    int side;
    int points;
    int tick;
};

struct TeamRow {
    std::string name;
    int score;
    int events;
};

struct State {
    bool active;
    std::string home;
    std::string away;
    int period;
    int seq;
    int tick;
    int undone;
    std::vector<Event> events;
};

std::vector<std::string> tokenizeLine(const std::string &line);
std::string upperText(const std::string &text);
bool parseInteger(const std::string &text, long long &out);
bool parseBounded(const std::string &text, int low, int high, int &out);
bool validName(const std::string &text);
bool sameName(const std::string &left, const std::string &right);

State newState();
void activateState(State &state, const std::string &home, const std::string &away, int period);
std::string teamName(const State &state, int side);
int sideForName(const State &state, const std::string &name);
void renameTeam(State &state, int side, const std::string &name);
Event appendEvent(State &state, int side, int points, int tick);
int undoEvents(State &state, int count);
int teamScore(const State &state, int side);
int teamEvents(const State &state, int side);
const Event *lastEvent(const State &state);
int totalPoints(const State &state);
std::vector<TeamRow> scoreTable(const State &state);

std::vector<std::string> handleInit(State &state, const std::vector<std::string> &args);
std::vector<std::string> handleTeam(State &state, const std::vector<std::string> &args);
std::vector<std::string> handleScore(State &state, const std::vector<std::string> &args);
int parseSide(const std::string &text);

std::vector<std::string> handleUndo(State &state, const std::vector<std::string> &args);
bool parseCount(const std::vector<std::string> &args, int &out);

std::vector<std::string> handleQuery(State &state, const std::vector<std::string> &tokens);
std::vector<std::string> queryTeamScore(const State &state, const std::string &name);
std::vector<std::string> queryLast(const State &state);
std::vector<std::string> queryRange(const State &state, const std::vector<std::string> &args);
std::vector<std::string> queryTotal(const State &state);

std::vector<TeamRow> buildRows(const State &state);
std::vector<TeamRow> rankRows(std::vector<TeamRow> rows, int topK);
std::vector<std::string> handleRank(State &state, const std::vector<std::string> &args);

std::vector<int> collectPoints(const State &state);
int floorMean(int total, int count);
int lowerMedian(const std::vector<int> &points);
std::vector<std::vector<int> > buckets(const std::vector<int> &points);
std::vector<std::string> handleStats(State &state, const std::vector<std::string> &args);

std::vector<std::string> handleState(State &state, const std::vector<std::string> &args);
std::vector<std::string> dispatch(State &state, const std::vector<std::string> &tokens);
void runStream(const std::vector<std::string> &lines);

#endif
