#ifndef TRAVEL_APP_HPP
#define TRAVEL_APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

namespace tp {

struct Leg {
    std::string id;
    std::string src;
    std::string dst;
    std::string mode;
    long long dist;
    long long cost;
    long long mins;
    long long traffic;
};

struct Route {
    long long mins;
    long long cost;
    long long score;
    long long order;
    std::string path;
    std::string ids;
};

struct HistEntry {
    std::string op;
    bool has_before;
    Leg before;
    bool has_after;
    Leg after;
};

struct Store {
    std::map<std::string, Leg> legs;
    std::vector<HistEntry> history;
};

std::vector<std::string> splitLine(const std::string &line);
bool validName(const std::string &token);
bool parseInteger(const std::string &token, long long &value);
bool parseMode(const std::string &token, std::string &mode);
bool parsePref(const std::string &token, std::string &pref);
const std::vector<std::string> &allModes();

bool hasLeg(Store &store, const std::string &id);
Leg *getLeg(Store &store, const std::string &id);
void putLeg(Store &store, const Leg &leg);
bool dropLeg(Store &store, const std::string &id);
std::vector<Leg> allSorted(Store &store);

void record(Store &store, const std::string &op, const Leg *before, const Leg *after);
std::vector<std::string> cmdUndo(Store &store, const std::vector<std::string> &args);

std::vector<std::string> cmdAdd(Store &store, const std::vector<std::string> &args);
std::vector<std::string> cmdUpdate(Store &store, const std::vector<std::string> &args);
std::vector<std::string> cmdDelete(Store &store, const std::vector<std::string> &args);

std::vector<std::string> cmdList(Store &store, const std::vector<std::string> &args);

std::vector<Route> ranked(Store &store, const std::string &src,
                          const std::string &dst, long long budget,
                          const std::string &pref);
std::vector<std::string> cmdPlan(Store &store, const std::vector<std::string> &args);
std::vector<std::string> cmdRank(Store &store, const std::vector<std::string> &args);

std::vector<std::string> cmdStats(Store &store, const std::vector<std::string> &args);
std::vector<std::string> dispatch(Store &store,
                                  const std::vector<std::string> &tokens);

}  // namespace tp

#endif
