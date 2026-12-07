#ifndef TRIP_PLANNER_APP_HPP
#define TRIP_PLANNER_APP_HPP

#include <cstddef>
#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Route {
    int rid = 0;
    std::string origin;
    std::string dest;
    long long distance = 0;
    long long minutes = 0;
    long long cost = 0;
    long long traffic = 0;
};

struct TripStore {
    std::map<int, Route> routes;
};

struct HistoryAction {
    std::string op;
    bool hasBefore = false;
    bool hasAfter = false;
    Route before;
    Route after;
};

struct TripHistory {
    std::vector<HistoryAction> actions;
};

std::vector<std::string> splitLine(const std::string &line);
bool parseRange(const std::string &text, long long low, long long high, long long &value);
bool validCity(const std::string &token);
bool isMode(const std::string &mode);
bool parseRouteArgs(const std::vector<std::string> &tokens, Route &route);

const Route *findRoute(const TripStore &store, int rid);
Route *findRoute(TripStore &store, int rid);
bool storeHasCapacity(const TripStore &store);
void storeInsert(TripStore &store, const Route &route);
void storeRemove(TripStore &store, int rid);
std::vector<Route> sortedRoutes(const TripStore &store);
int cityCount(const TripStore &store);

void historyRecord(TripHistory &history, const std::string &op,
                   const Route *before, const Route *after);
std::vector<std::string> historyUndo(TripHistory &history, TripStore &store);

std::vector<std::string> addRoute(TripStore &store, TripHistory &history,
                                  const std::vector<std::string> &tokens);
std::vector<std::string> updateRoute(TripStore &store, TripHistory &history,
                                     const std::vector<std::string> &tokens);
std::vector<std::string> deleteRoute(TripStore &store, TripHistory &history,
                                     const std::vector<std::string> &tokens);

long long edgeWeight(const Route &route, const std::string &mode);
std::vector<std::string> listRoutes(const TripStore &store,
                                    const std::vector<std::string> &tokens);
std::vector<std::string> planTrip(const TripStore &store,
                                  const std::vector<std::string> &tokens);

std::vector<std::string> rankRoutes(const TripStore &store,
                                    const std::vector<std::string> &tokens);

std::vector<std::string> statsReport(const TripStore &store);

#endif
