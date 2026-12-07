#pragma once

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

using namespace std;
using ll = long long;

const int DEPT_COUNT = 4;
const ll MAX_MONEY = 1000000000LL;
const ll MAX_INT = 1000000000000000LL;
const int TICK_BUDGET = 4000;
const int HISTORY_LIMIT = 64;
const ll LEVEL_STEP = 100000;
const ll LEVEL_CAP = 10;
const ll BASE_PRICE = 10000;

struct State {
    bool initialized = false;
    ll cash = 0;
    ll baseRev = 0;
    ll baseOpex = 0;
    ll priceBp = BASE_PRICE;
    ll ticks = 0;
    ll totalRev = 0;
    ll totalOpex = 0;
    ll invested = 0;
    ll levels[DEPT_COUNT] = {0, 0, 0, 0};
    ll deptInvest[DEPT_COUNT] = {0, 0, 0, 0};
    vector<ll> nets;
    ll best = 0;
    ll worst = 0;
};

struct HistoryEntry {
    string label;
    State saved;
};

struct History {
    vector<HistoryEntry> entries;
};

struct RankRow {
    string name;
    ll level;
    ll invested;
    ll score;
};

const char *deptName(int code);
int deptCode(const string &name);

vector<string> splitTokens(const string &line);
bool parseInteger(const string &text, ll &out);
bool parseNonneg(const string &text, ll &out);
string upperOf(const string &text);

State newState();
ll levelFor(ll amount);
State snapshot(const State &state);
void restore(State &state, const State &saved);

ll truncDiv(ll num, ll den);
ll tickRevenue(const State &state);
ll tickOpex(const State &state);
vector<string> doInit(const vector<string> &tokens, State &state);
vector<string> doStep(const vector<string> &tokens, State &state);
vector<string> doInvest(const vector<string> &tokens, State &state);
vector<string> doPrice(const vector<string> &tokens, State &state);

History newHistory();
void clearHistory(History &history);
void recordAction(History &history, const string &label, const State &saved);
int historyDepth(const History &history);
string historyLast(const History &history);
string undoAction(History &history, State &state);

vector<string> doQuery(const vector<string> &tokens, const State &state, const History &history);

ll deptScore(ll level, ll invested);
vector<RankRow> rankRows(const State &state);
vector<string> rankLines(const State &state);

ll netTotal(const State &state);
ll medianNet(const State &state);
ll runwayTicks(const State &state);
vector<string> statsLines(const State &state);
ll valuationOf(const State &state);
string gradeFor(ll valuation);
vector<string> evalLines(const State &state);
