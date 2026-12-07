#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const long long MAX_PLAYS = 10000;
const long long MAX_TARGET = 1000000;
const long long MAX_TURNS = 100000;
const long long MAX_POINTS = 100000;
const long long MAX_RISK = 1000;
const long long INT_CAP = 1000000000000;
const int MAX_TOKEN = 32;

struct Play {
    std::string id;
    std::string name;
    long long points;
    long long risk;
    long long turn;
};

struct Store {
    bool active;
    std::string name;
    long long target;
    long long maxTurns;
    std::vector<Play> plays;
    long long turnSeq;
};

struct Record {
    std::string op;
    Play play;
};

struct History {
    std::vector<Record> records;
};

struct Agg {
    long long count;
    long long sum;
    long long mean;
    long long median;
    long long low;
    long long high;
    long long risk;
    long long eval;
    std::string grade;
};

std::vector<std::string> splitFields(const std::string &line);
std::string upperToken(const std::string &token);
bool parseStrictInt(const std::string &tok, long long &out);
bool validToken(const std::string &tok);
bool inRange(long long value, long long low, long long high);
std::string errCode(const std::string &code);

Play makePlay(const std::string &id, const std::string &name,
              long long points, long long risk, long long turn);
void storeReset(Store &st);
bool storeInit(Store &st, const std::string &name,
               long long target, long long maxTurns);
long long storeCount(const Store &st);
long long storeFreeSlots(const Store &st);
bool storeAtCapacity(const Store &st);
long long storeIndexOf(const Store &st, const std::string &pid);
bool storeHas(const Store &st, const std::string &pid);
long long storeNextTurn(Store &st);
void storeInsert(Store &st, const Play &play);
void storeRemoveAt(Store &st, long long idx);

std::string doInit(Store &st, const std::vector<std::string> &fields);
std::string doAdd(Store &st, History &hist,
                  const std::vector<std::string> &fields);
std::string doUpd(Store &st, History &hist,
                  const std::vector<std::string> &fields);
std::string doDel(Store &st, History &hist,
                  const std::vector<std::string> &fields);

void histRecord(History &hist, const std::string &op, const Play &play);
long long histDepth(const History &hist);
void histReset(History &hist);
long long applyInverse(Store &st, const Record &record);
bool undoApply(Store &st, History &hist, long long k, long long &reverted);
std::string doUndo(Store &st, History &hist,
                   const std::vector<std::string> &fields);

bool queryMatches(const Play &play, long long low, long long high,
                  long long maxRisk);
std::vector<std::string> doQuery(const Store &st,
                                 const std::vector<std::string> &fields);

long long metricOf(const Play &play, const std::string &mode);
std::vector<std::string> doTop(const Store &st,
                               const std::vector<std::string> &fields);

long long truncDiv(long long num, long long den);
long long medianOf(std::vector<long long> &points);
std::string gradeOf(long long eval, long long count);
Agg aggregate(const Store &st);
std::vector<std::string> doStats(const Store &st);

std::vector<std::string> dispatch(Store &st, History &hist,
                                  const std::vector<std::string> &fields);

#endif
