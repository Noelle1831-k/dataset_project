#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

using namespace std;

const int MAX_ROLLS = 200;
const int MAX_HISTORY = 128;
const long long RNG_MODULUS = 2147483647LL;
const long long RNG_MULTIPLIER = 48271LL;

struct Roll {
    int id;
    vector<int> dice;
    int total;
    int score;
    string kind;
};

struct Action {
    int seq;
    string label;
    string detail;
};

struct Snapshot {
    vector<Roll> rolls;
    int nextId;
    long long rng;
    int actionLen;
    int actionSeq;
    string label;
    string detail;
};

struct State {
    bool ready;
    int dice;
    int sides;
    int seed;
    long long rng;
    vector<Roll> rolls;
    int nextId;
    vector<Snapshot> history;
    vector<Action> actions;
    int undos;
    int actionSeq;
};

State newState();
void resetState(State &st, int dice, int sides, int seed);
int nextValue(State &st);
int findRoll(const State &st, int rid);
Snapshot cloneState(const State &st);
void restoreState(State &st, const Snapshot &snap);

string trim(const string &text);
vector<string> tokenize(const string &line);
bool parseInt(const string &tok, int &out);
bool parseRange(const string &tok, int lo, int hi, int &out);
string fail(const string &code);

void pushSnapshot(State &st, const string &label, const string &detail);
void recordAction(State &st, const string &label, const string &detail);

string runInit(State &st, const vector<string> &toks);
string runRoll(State &st, const vector<string> &toks);
string runDrop(State &st, const vector<string> &toks);
string runUndo(State &st, const vector<string> &toks);

string runQuery(State &st, const vector<string> &toks);
string runLog(const State &st, int wanted);
string describeRoll(const Roll &rec);

void scoreRoll(const vector<int> &dice, int total, int sides, int &score, string &kind);
vector<int> sortedFaces(const vector<int> &dice);
bool isStraight(const vector<int> &arr);
bool better(const Roll &a, const Roll &b);
vector<Roll> rankRolls(const vector<Roll> &rolls, int k);
string runRank(State &st, const vector<string> &toks);

int medianOf(vector<int> values);
const Roll *bestRoll(const vector<Roll> &rolls);
string runStats(State &st, const vector<string> &toks);

string dispatch(State &st, const vector<string> &toks);

#endif
