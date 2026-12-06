#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using ll = long long;

const int MAX_SHAPES = 1000;
const int MAX_HISTORY = 2000;
const ll MAX_INT = 1000000000LL;

struct Shape {
    std::string id;
    std::string kind;
    ll x = 0;
    ll y = 0;
    ll w = 0;
    ll h = 0;
    int rot = 0;
    int skew = 0;
    ll area = 0;
};

struct HistoryRec {
    std::string type;
    Shape shape;
};

struct State {
    ll cw = 1000;
    ll ch = 1000;
    std::vector<Shape> shapes;
    std::vector<HistoryRec> history;
};

std::vector<std::string> tokenizeLine(const std::string &line);
bool parseInteger(const std::string &text, ll &value);
bool validId(const std::string &text);
bool validKind(const std::string &text);
bool validOp(const std::string &text);
bool inRange(ll value, ll low, ll high);

State newState(ll width, ll height);
int findIndex(const State &state, const std::string &id);
ll shapeArea(const Shape &shape);
void refreshArea(Shape &shape);
bool addShape(State &state, Shape shape);
Shape removeAt(State &state, int index);
int countKind(const State &state, const std::string &kind);
int kindIndex(const std::string &kind);

bool cmdCanvas(State &state, const std::vector<std::string> &toks);
bool cmdDef(State &state, const std::vector<std::string> &toks);
bool cmdApply(State &state, const std::vector<std::string> &toks);
bool cmdDelete(State &state, const std::vector<std::string> &toks);

void record(State &state, const std::string &action, const Shape &shape);
int undo(State &state, HistoryRec &rec);
bool cmdUndo(State &state, const std::vector<std::string> &toks);

std::vector<const Shape *> byId(const State &state);
void printShape(const Shape &shape);
bool cmdList(State &state, const std::vector<std::string> &toks);
bool cmdFind(State &state, const std::vector<std::string> &toks);
bool cmdIntersect(State &state, const std::vector<std::string> &toks);
bool dispatchQuery(State &state, const std::vector<std::string> &toks);

std::vector<const Shape *> ordered(const State &state, const std::string &kind);
bool cmdRank(State &state, const std::vector<std::string> &toks);

struct Stats {
    ll count = 0;
    ll total = 0;
    ll average = 0;
    ll maximum = 0;
    ll minimum = 0;
    ll rect = 0;
    ll circle = 0;
    ll tri = 0;
    ll rotated = 0;
    ll skewed = 0;
    ll undo = 0;
};

Stats summarize(const State &state);
bool cmdStats(State &state, const std::vector<std::string> &toks);
bool dispatch(State &state, const std::vector<std::string> &toks);
int run(std::istream &input);
