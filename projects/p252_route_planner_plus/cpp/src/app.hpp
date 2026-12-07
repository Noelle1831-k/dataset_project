#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

struct Route {
    std::string id;
    std::string mode;
    std::string origin;
    std::string dest;
    long long dist;
    long long minutes;
    long long cost;
    long long traffic;
};

struct RouteStore {
    std::map<std::string, Route> routes;
    Route *get(const std::string &id);
    bool has(const std::string &id) const;
    void put(const Route &route);
    void remove(const std::string &id);
    int count() const;
    std::vector<std::string> ids() const;
    std::map<std::string, Route> snapshot() const;
    void restore(const std::map<std::string, Route> &saved);
};

struct History {
    int limit;
    std::vector<std::pair<std::string, std::map<std::string, Route> > > entries;
    History();
    int depth() const;
    void remember(const std::string &label, RouteStore &store);
    std::string undo(RouteStore &store);
};

struct CommandResult {
    bool ok;
    std::string message;
};

struct Stats {
    long long count;
    long long sum;
    long long mean;
    long long median;
    long long minimum;
    long long maximum;
};

bool validToken(const std::string &text);
bool parseInteger(const std::string &text, long long &value);
bool parseBounded(const std::string &text, long long low, long long high,
                  long long &value, std::string &error);
std::string upperText(const std::string &text);
int modeCode(const std::string &text);
bool modeOk(const std::string &text);
std::string fieldName(const std::string &text);
bool parseRouteArgs(const std::vector<std::string> &args, Route &route,
                    std::string &error);

long long computeScore(const Route &route);
std::vector<Route> sortedForRank(const std::vector<Route> &routes);
std::vector<Route> topRoutes(RouteStore &store, const std::string &mode, int limit);

CommandResult addRoute(RouteStore &store, History &history,
                       const std::vector<std::string> &args);
CommandResult updateRoute(RouteStore &store, History &history,
                          const std::vector<std::string> &args);
CommandResult deleteRoute(RouteStore &store, History &history,
                          const std::vector<std::string> &args);
CommandResult undoCommand(History &history, RouteStore &store);

std::vector<Route> selectRoutes(RouteStore &store, const std::string &mode,
                                long long maxScore);
std::string formatRoute(const Route &route);
bool routeMatches(const Route &route, const std::string &mode, long long maxScore);

Stats statistics(RouteStore &store, const std::string &mode);
std::string statsLine(RouteStore &store, const std::string &mode);
std::vector<std::string> dispatch(RouteStore &store, History &history,
                                  const std::vector<std::string> &tokens);
int main();

#endif
