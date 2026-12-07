#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <iostream>

using namespace std;

const int MAX_SPECIES = 64;
const int MAX_RUNS = 512;

struct Species {
    string sid;
    int atoms;
    int bondEnergy;
    int entropy;
    int barrier;
};

struct RunRecord {
    int runId;
    string reactant;
    string catalyst;
    int deltaE;
    int activation;
    int rate;
    int yieldPct;
    string verdict;
};

struct Store {
    map<string, Species> species;
    vector<RunRecord> runs;
    int nextRunId;
};

struct HistoryEntry {
    string kind;
    string sid;
    bool hasPrevious;
    Species previous;
    int runId;
};

struct History {
    vector<HistoryEntry> stack;
    int limit;
};

struct RankPair {
    long long value;
    RunRecord rec;
};

struct RankEntry {
    int position;
    int runId;
    long long value;
};

struct Stats {
    int count;
    int firstId;
    int lastId;
    long long rateSum;
    long long absDeltaSum;
    long long activationSum;
    long long meanRate;
    long long meanActivation;
    long long medianRate;
    int maxRate;
    int minRate;
    int maxActivation;
    int minActivation;
    int exergic;
    int endergic;
    int neutral;
};

vector<string> tokenize(const string &line);
bool isSpaceLine(const string &line);
bool parseIntStrict(const string &tok, long long &out);
bool parseBounded(const string &tok, long long low, long long high, long long &out);
bool validId(const string &tok);
bool parseVerdict(const string &tok, string &out);
bool parseKey(const string &tok, string &out);

void storeReset(Store &st);
void storeInit(Store &st);
Species *getSpecies(Store &st, const string &sid);
bool canAddSpecies(Store &st, const string &sid);
bool putSpecies(Store &st, const Species &sp);
bool removeSpecies(Store &st, const string &sid);
bool addRun(Store &st, const RunRecord &rec);
RunRecord *findRun(Store &st, int runId);
bool popRun(Store &st, RunRecord &out);

long long computeBarrier(int barrier, int factor);
int computeDelta(const Species &reactant, const Species &catalyst);
long long computeActivation(const Species &reactant, const Species &catalyst,
                            int tempC, int pressureKPa, int factor);
int computeYield(long long activation);
long long computeRate(const Species &reactant, const Species &catalyst, long long activation);
string classify(int deltaE);
bool registerSpecies(Store &st, const string &sid, int atoms, int bond, int entropy, int barrier,
                     Species &previous, bool &hadPrevious);
int simulateRun(Store &st, const string &rid, const string &cid,
                int tempC, int pressureKPa, int factor, RunRecord &out);

void historyInit(History &hist);
void historyClear(History &hist);
int historyDepth(const History &hist);
void recordSpeciesChange(History &hist, const string &sid, const Species *previous);
void recordRunChange(History &hist, const RunRecord &rec);
bool undoLast(Store &st, History &hist, string &kind);

vector<RunRecord> selectAll(Store &st);
vector<RunRecord> selectByVerdict(Store &st, const string &verdict);
bool filterQuery(Store &st, bool hasFilter, const string &raw, vector<RunRecord> &rows, string &err);
vector<RunRecord> scanRange(Store &st, int lowId, int highId);
void countByVerdict(Store &st, int &exergic, int &endergic, int &neutral);

long long keyValue(const RunRecord &rec, const string &key);
vector<RankPair> sortDesc(const vector<RunRecord> &rows, const string &key);
vector<RankEntry> topK(Store &st, int k, const string &key);
const RunRecord *bestRun(Store &st, const string &key);

long long medianOf(const vector<long long> &values);
Stats collectStats(Store &st);
void formatStats(const Stats &stats, vector<string> &out);
string formatRun(const RunRecord &rec);

#endif
