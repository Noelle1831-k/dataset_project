#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

constexpr int MODE_COUNT = 4;
constexpr long long MAX_VALUE = 1000000000LL;
constexpr int MAX_STOP_LEN = 15;
constexpr int CAPACITY = 8192;

struct Leg {
    int id = 0;
    int mode = 0;
    std::string src;
    std::string dst;
    long long dist = 0;
    long long dur = 0;
};

struct Store {
    std::vector<Leg> legs;
    int nextId = 1;
};

struct HistoryEntry {
    int kind;
    int legId;
    Leg snapshot;
    long long oldDist;
    long long oldDur;
};

struct History {
    std::vector<HistoryEntry> stack;
};

struct RouteResult {
    long long dur = 0;
    long long dist = 0;
    std::vector<int> ids;
    bool found = false;
};

std::vector<std::string> tokenize(const std::string &line);
bool isDigits(const std::string &text);
bool parseUint(const std::string &text, long long &out);
int parseMode(const std::string &text);
std::string modeName(int code);
bool parseStop(const std::string &text, std::string &out);

int storeSize(const Store &store);
Leg *storeFind(Store &store, int legId);
Leg *storeAlloc(Store &store, int mode, const std::string &src, const std::string &dst, long long dist, long long dur);
bool storeDrop(Store &store, int legId);
void storeRestore(Store &store, const Leg &leg);
std::vector<Leg> storeOrdered(const Store &store);
std::vector<Leg> storeByMode(const Store &store, int mode);
bool storeTouch(Store &store, int legId, long long dist, long long dur);

void historyRecordAdd(History &history, const Leg &leg);
void historyRecordUpdate(History &history, const Leg &leg);
void historyRecordDelete(History &history, const Leg &leg);
bool historyUndo(History &history, Store &store, int &outId);

std::vector<std::string> applyAdd(Store &store, History &history, int mode, const std::string &src, const std::string &dst, long long dist, long long dur);
std::vector<std::string> applyUpdate(Store &store, History &history, int legId, long long dist, long long dur);
std::vector<std::string> applyDelete(Store &store, History &history, int legId);

std::vector<std::string> listLines(const Store &store, int mode, long long limit);
bool routeBetter(const RouteResult &cand, const RouteResult &best);
bool bestRoute(const Store &store, const std::string &src, const std::string &dst, RouteResult &out);

long long speedBp(const Leg &leg);
bool faster(const Leg &left, const Leg &right);
std::vector<std::string> rankLines(const Store &store, int mode, long long k);

std::string modeStatsLine(const Store &store, int mode);
std::vector<std::string> statsLines(const Store &store);

int runCli();

#endif
