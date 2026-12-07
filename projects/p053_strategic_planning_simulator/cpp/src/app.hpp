#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <cstddef>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

struct Unit {
    std::string uid;
    std::string name;
    std::string kind;
    std::string status;
    long long power;
    long long cost;
};

struct Store {
    long long tick;
    long long budget;
    std::map<std::string, Unit> units;
    Store();
    void reset(long long start_budget);
    void add(const Unit &unit);
    Unit *get(const std::string &uid);
    bool has(const std::string &uid) const;
    bool remove(const std::string &uid);
    std::vector<std::string> ids() const;
    std::vector<std::string> liveIds() const;
    long long countStatus(const std::string &status) const;
};

struct Snapshot {
    long long tick;
    long long budget;
    std::map<std::string, Unit> units;
};

struct History {
    std::vector<Snapshot> stack;
    History();
    void clear();
    void push(const Snapshot &snap);
    bool undo(Store &store);
    size_t size() const;
};

struct Agg {
    long long n_active;
    long long n_reserve;
    long long n_retired;
    long long sum_power;
    long long sum_cost;
    long long active_power;
};

std::vector<std::string> splitWs(const std::string &line);
bool isAlphaNum(const std::string &text);
bool parseInteger(const std::string &text, long long &out);
bool inRange(long long value, long long low, long long high);
bool kindOk(const std::string &kind);

Snapshot capture(const Store &store);
void restore(Store &store, const Snapshot &snap);

std::string opAdd(Store &store, const std::vector<std::string> &args);
std::string opUpdate(Store &store, const std::vector<std::string> &args);
std::string opDelete(Store &store, const std::vector<std::string> &args);
std::string opStep(Store &store, const std::vector<std::string> &args);
long long advance(Store &store);

std::vector<std::string> opList(Store &store, const std::vector<std::string> &args);
std::vector<std::string> opQuery(Store &store, const std::vector<std::string> &args);
std::string formatUnit(const Unit &unit);

std::vector<std::string> opTop(Store &store, const std::vector<std::string> &args);
bool rankLess(const Unit &a, const Unit &b);
long long bestPower(const std::vector<Unit> &units);

Agg collect(const Store &store);
std::vector<std::string> opEval(Store &store, const std::vector<std::string> &args);
std::vector<std::string> opStats(Store &store, const std::vector<std::string> &args);

#endif
