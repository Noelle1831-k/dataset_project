#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <iostream>
#include <algorithm>

using ll = long long;

const int MAX_CASES = 300;
const int MAX_SUITES = 50;
const int DURATION_MAX = 100000;
const int INT_LIMIT = 2147483647;
const int MAX_ID_LEN = 24;

struct CaseItem {
    std::string cid;
    std::string suite;
    int priority;
    int duration;
};

struct Store {
    std::map<std::string, long long> suites;
    std::map<std::string, CaseItem> cases;
    std::vector<std::string> suiteOrder;
};

struct Record {
    std::string op;
    std::string sid;
    CaseItem item;
    bool hasItem;
};

using History = std::vector<Record>;

// parser.cpp
std::vector<std::string> splitLine(const std::string &line);
bool parseUint(const std::string &token, ll &out);
bool parseRange(const std::string &token, ll low, ll high, ll &out);
bool validId(const std::string &token);
std::string commandName(const std::string &token);

// store.cpp
ll scoreOf(const CaseItem &item);
bool hasSuite(const Store &st, const std::string &sid);
std::string addSuite(Store &st, const std::string &sid, ll budget);
std::string addCase(Store &st, const CaseItem &item);
std::vector<CaseItem> casesFor(const Store &st, const std::string &sid);
ll foldDurations(const Store &st, const std::string &sid);
std::vector<std::string> dropSuite(Store &st, const std::string &sid);

// mutations.cpp
std::vector<std::string> cmdSuite(Store &st, History &hist, const std::vector<std::string> &toks);
std::vector<std::string> cmdCase(Store &st, History &hist, const std::vector<std::string> &toks);
std::vector<std::string> cmdUpdate(Store &st, History &hist, const std::vector<std::string> &toks);
std::vector<std::string> cmdDel(Store &st, History &hist, const std::vector<std::string> &toks);

// history.cpp
void pushRecord(History &hist, const Record &rec);
std::vector<std::string> cmdUndo(Store &st, History &hist, const std::vector<std::string> &toks);

// query.cpp
bool matches(const CaseItem &item, const std::string &sid, int minPriority);
std::vector<CaseItem> scanSuite(const Store &st, const std::string &sid, int minPriority);
std::vector<std::string> cmdQuery(Store &st, History &hist, const std::vector<std::string> &toks);

// ranking.cpp
bool priorityLess(const CaseItem &left, const CaseItem &right);
bool scoreLess(const CaseItem &left, const CaseItem &right);
std::vector<std::string> cmdRank(Store &st, History &hist, const std::vector<std::string> &toks);
std::vector<std::string> cmdSchedule(Store &st, History &hist, const std::vector<std::string> &toks);

// analytics.cpp
ll meanScore(const std::vector<CaseItem> &cases);
int lowerMedian(std::vector<int> values);
int overBudgetCount(const Store &st);
std::vector<std::string> cmdStats(Store &st, History &hist, const std::vector<std::string> &toks);

// main.cpp
int run(std::istream &in);

#endif
