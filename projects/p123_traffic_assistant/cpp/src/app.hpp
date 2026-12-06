#pragma once

#include <cstddef>
#include <map>
#include <string>
#include <vector>

struct Road {
    std::string id;
    std::string a;
    std::string b;
    long long length;
    long long quality;
    long long flow;
    long long accident;
};

struct HistoryEntry {
    std::string kind;
    std::string id;
    bool hasBefore;
    Road before;
};

struct State {
    std::map<std::string, Road> roads;
    std::vector<HistoryEntry> history;
};

State initState();
Road makeRoad(const std::string &id, const std::string &a, const std::string &b,
              long long length, long long quality);
Road *findRoad(State &state, const std::string &id);
const Road *findRoad(const State &state, const std::string &id);
void storeRoad(State &state, const Road &road);
bool removeRoad(State &state, const std::string &id);
std::vector<Road> sortedRoads(const State &state);
std::vector<Road> incidentRoads(const State &state, const std::string &node);
bool nodeExists(const State &state, const std::string &node);
std::size_t roadCount(const State &state);

bool validId(const std::string &token);
bool parseInteger(const std::string &token, long long &value);
bool exactArgs(const std::vector<std::string> &args, std::size_t count);
bool parseCommand(const std::string &line, std::string &command,
                  std::vector<std::string> &args);

void record(State &state, const std::string &kind, const std::string &id,
            const Road *before);
std::string undoLast(State &state);

std::vector<std::string> commandRoad(State &state, const std::vector<std::string> &args);
std::vector<std::string> commandFlow(State &state, const std::vector<std::string> &args);
std::vector<std::string> commandAccident(State &state, const std::vector<std::string> &args);
std::vector<std::string> commandQuality(State &state, const std::vector<std::string> &args);
std::vector<std::string> commandDel(State &state, const std::vector<std::string> &args);

long long edgeCost(const Road &road, const std::string &mode);
bool routeCost(const State &state, const std::string &start, const std::string &finish,
               const std::string &mode, long long &result);
std::vector<std::string> commandRoute(State &state, const std::vector<std::string> &args);
std::string formatRoad(const Road &road);
std::vector<std::string> commandList(State &state, const std::vector<std::string> &args);

long long congestionScore(const Road &road);
std::vector<Road> rankedRoads(const State &state);
std::vector<std::string> commandTop(State &state, const std::vector<std::string> &args);

std::string networkStats(const State &state);
std::vector<std::string> commandStats(State &state, const std::vector<std::string> &args);
