#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

const int MAX_ID_LEN = 16;
const int MAX_METRIC_LEN = 16;
const long long VALUE_LIMIT = 1000000;
const long long MAX_BP = 1000000;
const int MAX_POINTS = 256;

struct Point {
    std::string id;
    std::string metric;
    long long value;
};

struct Store {
    std::vector<Point> items;
    std::vector<std::string> ids;
};

struct HistoryEntry {
    std::string kind;
    std::string id;
    std::string metric;
    long long old_value;
    long long value;
};

struct History {
    std::vector<HistoryEntry> entries;
};

struct Outcome {
    bool ok;
    std::string payload;
};

struct Stats {
    long long n;
    long long sum;
    long long min_value;
    long long max_value;
    long long mean;
    long long median;
    long long mad;
    long long span;
    long long scale;
};

struct RankRow {
    long long score;
    long long dev;
    std::string id;
    long long value;
};

std::vector<std::string> tokenize(const std::string &line);
bool isAsciiAlnum(char ch);
bool validIdent(const std::string &token, int limit);
bool validMetric(const std::string &token);
bool parseInteger(const std::string &token, long long &out);
bool inValueRange(long long value);
long long truncDiv(long long num, long long den);
bool parseCount(const std::string &token, long long &out);
bool parseBp(const std::string &token, long long &out);

Store newStore();
int pointCount(const Store &store);
const Point *findPoint(const Store &store, const std::string &pid);
bool insertPoint(Store &store, const std::string &pid, const std::string &metric, long long value);
bool removePoint(Store &store, const std::string &pid, Point &out);
bool overwriteValue(Store &store, const std::string &pid, long long value, long long &old_value);
std::vector<Point> collectMetric(const Store &store, const std::string &metric);

History newHistory();
void recordEntry(History &hist, const HistoryEntry &entry);
bool undoLast(Store &store, History &hist, std::string &pid_out);

Outcome applyAdd(Store &store, History &hist, const std::string &pid,
                 const std::string &metric, const std::string &value_token);
Outcome applyUpd(Store &store, History &hist, const std::string &pid,
                 const std::string &value_token);
Outcome applyDel(Store &store, History &hist, const std::string &pid);

bool inBounds(long long value, long long lo, long long hi);
bool boundsOk(long long lo, long long hi);
std::vector<Point> selectPoints(const Store &store, const std::string &metric,
                                long long lo, long long hi);
std::vector<Point> rangeScan(const Store &store, const std::string &metric,
                             long long lo, long long hi);

Stats describe(const Store &store, const std::string &metric);
std::string formatStats(const Stats &stats);
long long deviation(long long value, long long mean);
long long scoreBp(long long dev, long long scale);

std::vector<RankRow> rankTop(const Store &store, const std::string &metric, long long k);
void scanAnomalies(const Store &store, const std::string &metric, long long bp,
                   long long k, long long &total, std::vector<RankRow> &rows);

#endif
