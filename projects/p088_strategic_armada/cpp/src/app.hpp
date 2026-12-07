#ifndef STRATEGIC_ARMADA_APP_HPP
#define STRATEGIC_ARMADA_APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include <vector>

const int SECTOR_MIN = 0;
const int SECTOR_MAX = 9;
const long long POWER_CAP = 400;
const long long MAX_CREDITS = 1000000;
const long long MAX_FUEL = 1000000;
const int DEFAULT_TOP = 5;
const int MAX_TOP = 20;
const std::size_t HISTORY_LIMIT = 200;

struct ClassSpec {
    long long cost;
    long long power;
    long long hull;
    long long fuel;
};

struct Ship {
    std::string sid;
    std::string cls;
    long long power = 0;
    long long hull = 0;
    int sector = 0;
    int upgrades = 0;
};

struct Snapshot {
    long long credits = 0;
    long long fuel = 0;
    long long destroyed = 0;
    std::vector<Ship> ships;
};

struct HistoryEntry {
    std::string name;
    Snapshot snap;
};

struct Armada {
    bool ready = false;
    long long credits = 0;
    long long fuel = 0;
    long long destroyed = 0;
    std::map<std::string, Ship> ships;
    std::vector<HistoryEntry> hist;
};

// parser.cpp
std::vector<std::string> tokenize(const std::string &line, bool &ok);
bool validId(const std::string &text);
bool parseIntToken(const std::string &text, long long &value);
bool parseBounded(const std::string &text, long long low, long long high, long long &value);
bool parseSector(const std::string &text, int &value);
bool parseClass(const std::string &text, std::string &cls);

// store.cpp
const ClassSpec *classSpec(const std::string &cls);
void resetArmada(Armada &state, long long credits, long long fuel);
Ship *findShip(Armada &state, const std::string &sid);
void addShip(Armada &state, const Ship &ship);
bool removeShip(Armada &state, const std::string &sid);
std::vector<std::string> orderedIds(const Armada &state);
Snapshot takeSnapshot(const Armada &state);
void restoreSnapshot(Armada &state, const Snapshot &snap);
std::string formatShipLine(const Ship &ship);

// history.cpp
void clearHistory(Armada &state);
void recordHistory(Armada &state, const std::string &name);
std::size_t historyDepth(const Armada &state);
bool undoHistory(Armada &state, std::string &name);

// mutations.cpp
void cmdInit(Armada &state, const std::vector<std::string> &args, std::vector<std::string> &out);
void cmdBuild(Armada &state, const std::vector<std::string> &args, std::vector<std::string> &out);
void cmdUpgrade(Armada &state, const std::vector<std::string> &args, std::vector<std::string> &out);
void cmdMove(Armada &state, const std::vector<std::string> &args, std::vector<std::string> &out);
void cmdEngage(Armada &state, const std::vector<std::string> &args, std::vector<std::string> &out);

// query.cpp
bool matchesSector(const Ship &ship, int sector);
std::vector<Ship> selectShips(Armada &state, int sector);
std::string sectorLabel(int sector);
void cmdQuery(Armada &state, const std::vector<std::string> &args, std::vector<std::string> &out);

// ranking.cpp
long long scoreOf(const Ship &ship);
bool rankLess(const Ship &a, const Ship &b);
std::vector<Ship> rankShips(Armada &state);
void cmdRank(Armada &state, const std::vector<std::string> &args, std::vector<std::string> &out);

// analytics.cpp
long long medianValue(std::vector<long long> &values);
long long meanValue(const std::vector<long long> &values);
int busiestSector(Armada &state);
std::vector<long long> collectPowers(Armada &state);
void cmdStats(Armada &state, const std::vector<std::string> &args, std::vector<std::string> &out);

#endif
