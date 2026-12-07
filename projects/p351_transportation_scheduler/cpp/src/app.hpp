#ifndef APP_HPP
#define APP_HPP

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

const int MAX_ROUTES = 1024;
const int MAX_HISTORY = 1024;

struct Route {
    std::string id;
    std::string origin;
    std::string destination;
    std::string mode;
    int distance;
    int duration;
    int cost;
    int traffic;
};

struct Store {
    std::vector<Route> routes;
};

struct HistoryOp {
    std::string kind;
    Route route;
};

struct History {
    std::vector<HistoryOp> ops;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &text, long long &value);
bool parseIntToken(const std::string &text, long long low, long long high, int &value);
bool validName(const std::string &text);
bool validMode(const std::string &text);
int modeRank(const std::string &mode);

Route *storeFind(Store &store, const std::string &id);
std::string storeAdd(Store &store, const Route &route);
bool storeRemove(Store &store, const std::string &id);
int storeCount(const Store &store);
std::vector<Route> storeOrdered(const Store &store);
int effectiveTime(const Route &route);
Route routeCopy(const Route &route);

std::string mutationAdd(Store &store, History &history, const Route &route);
std::string mutationUpdate(Store &store, History &history, const std::string &id, int duration, int cost, int traffic);
std::string mutationDelete(Store &store, History &history, const std::string &id);

void historyPush(History &history, const std::string &kind, const Route &route);
std::string historyUndo(History &history, Store &store);

bool queryMatches(const Route &route, const std::string &origin, const std::string &destination, int maxCost);
std::vector<Route> querySelect(Store &store, const std::string &origin, const std::string &destination, int maxCost);
std::string routeRender(const Route &route);

long long rankingScore(const Route &route, int effective);
bool rankingCompare(const Route &left, const Route &right);
std::string rankingOption(int position, const Route &route);
std::vector<Route> rankingTop(Store &store, const std::string &origin, const std::string &destination, int maxCost, int limit);

std::vector<std::string> statsLines(const Store &store, const std::string &scope);

#endif
