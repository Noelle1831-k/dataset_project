#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <utility>
#include <vector>

const int kCapacity = 500;
const int kValueMin = -100000;
const int kValueMax = 100000;
const int kHistoryLimit = 200;

struct Record {
    std::string id;
    int value;
};

struct InverseOp {
    int kind;
    std::string id;
    int value;
};

struct HistoryFrame {
    std::vector<InverseOp> ops;
};

struct Dataset {
    std::map<std::string, int> records;
    int capacity;
    long long version;
};

struct History {
    std::vector<HistoryFrame> frames;
    std::size_t limit;
};

struct Anomaly {
    std::string id;
    int value;
    long long score;
};

struct Stats {
    int count;
    long long total;
    int minimum;
    int maximum;
    int mean;
    int median;
    int mad;
    int p10;
    int p90;
};

struct Parse {
    bool ok;
    int value;
};

std::vector<std::string> tokenize(const std::string &line);
bool isAlphaNumChar(char ch);
bool isValidId(const std::string &token);
Parse parseInteger(const std::string &token);
Parse parseValue(const std::string &token);
Parse parseBounded(const std::string &token, int low, int high);
bool parseId(const std::string &token, std::string &out);

void datasetInit(Dataset &dataset);
int dsCount(const Dataset &dataset);
bool dsHas(const Dataset &dataset, const std::string &ident);
bool dsGet(const Dataset &dataset, const std::string &ident, int &out);
void dsPut(Dataset &dataset, const std::string &ident, int value);
void dsRemove(Dataset &dataset, const std::string &ident);
bool dsCanInsert(const Dataset &dataset, int extra);
void dsTouch(Dataset &dataset);
std::vector<Record> dsPairs(const Dataset &dataset);
std::vector<int> dsValues(const Dataset &dataset);

InverseOp makeSet(const std::string &ident, int value);
InverseOp makeDel(const std::string &ident);
void historyInit(History &history);
std::size_t histDepth(const History &history);
void histPush(History &history, const std::vector<InverseOp> &ops);
void histReplay(Dataset &dataset, const HistoryFrame &frame);
int histUndo(Dataset &dataset, History &history);

std::string addRecord(Dataset &dataset, History &history, const std::string &ident, int value);
std::string setRecord(Dataset &dataset, History &history, const std::string &ident, int value);
std::string delRecord(Dataset &dataset, History &history, const std::string &ident);
std::string batchApply(Dataset &dataset, History &history, const std::vector<Record> &entries);
bool batchLimitOk(int size);

bool comparePairs(const Record &left, const Record &right);
std::vector<Record> sortedPairs(std::vector<Record> pairs);
bool inRange(const Record &pair, int low, int high);
std::vector<Record> scan(const Dataset &dataset, int low, int high);
bool boundsValid(int low, int high);
std::vector<std::string> formatListing(const std::vector<Record> &pairs);

long long truncDiv(long long numer, long long denom);
std::vector<int> sortValues(const std::vector<int> &values);
int medianOf(const std::vector<int> &values);
int percentileAt(const std::vector<int> &values, int percent);
std::vector<Anomaly> rankScores(std::vector<Anomaly> entries, std::size_t limit);
long long scoreOf(long long deviation, int denominator);

Stats computeStats(const Dataset &dataset);
std::vector<Anomaly> deviationScores(const Dataset &dataset, long long alpha);
std::pair<std::size_t, std::vector<Anomaly> > detect(const Dataset &dataset, long long alpha, std::size_t limit);
std::string formatStats(const Stats &stats);
std::vector<std::string> formatAnomaly(std::size_t found, const std::vector<Anomaly> &shown);
int clampValue(int value);

std::vector<std::string> dispatch(Dataset &dataset, History &history, const std::string &line);
std::vector<std::string> runLines(const std::vector<std::string> &lines);
int main(void);

#endif
