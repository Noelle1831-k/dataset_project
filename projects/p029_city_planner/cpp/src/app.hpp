#ifndef CITY_APP_HPP
#define CITY_APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

namespace city {

extern const int COST[5];
extern const int UPKEEP[5];
extern const char *TYPE_NAMES[5];

constexpr int TYPE_RES = 0;
constexpr int TYPE_COM = 1;
constexpr int TYPE_IND = 2;
constexpr int TYPE_PARK = 3;
constexpr int TYPE_ROAD = 4;
constexpr int MAX_LEVEL = 5;
constexpr int MAX_DIM = 80;
constexpr int MAX_BUILDINGS = 1024;
constexpr int MAX_BUDGET = 5000000;
constexpr int SERVED_RANGE = 4;
constexpr int MAX_HISTORY = 100;
constexpr int INT_MAX_VALUE = 2147483647;

struct Building {
    int id;
    int type;
    int x;
    int y;
    int level;
};

struct City {
    int w;
    int h;
    long long budget;
    int tax;
    int tick;
    int nextId;
    long long totalRev;
    long long totalUpk;
    vector<Building> buildings;
    vector<int> grid;
};

struct Metrics {
    long long pop;
    long long jobs;
    long long emp;
    long long happy;
    long long rev;
    long long upk;
    long long park;
    long long pol;
};

struct History {
    vector<City> frames;
};

City makeCity(int w, int h, long long budget, int tax);
int cellAt(const City &c, int x, int y);
Building *findBuilding(City &c, int id);
const Building *findBuilding(const City &c, int id);
bool placeBuilding(City &c, int type, int x, int y, int level);
bool removeBuilding(City &c, int id);
City cloneCity(const City &c);
void restoreCity(City &c, const City &snapshot);
vector<int> roadDistances(const City &c);
int buildingDistance(const City &c, const vector<int> &dist, const Building &b);

bool parseIntStrict(const string &text, int &value);
int parseType(const string &text);
bool inRange(int value, int low, int high);
string formatErr(const string &code);
string joinFields(const vector<string> &parts);

void unitOutputs(const Building &b, int served, long long &pop, long long &jobs,
                 long long &park, long long &pol);
long long contribution(const Building &b, int served);
long long upkeepOf(const Building &b);
Metrics computeMetrics(const City &c, const vector<int> &dist);
long long cityScore(const Metrics &m, long long budget);
string doStats(const City &c);
string buildingLine(const City &c, const vector<int> &dist, const Building &b);
vector<const Building *> selectByType(const City &c, int type);
string doQuery(const City &c, const vector<string> &args);
string doList(const City &c, const vector<string> &args);

bool doInit(const vector<string> &args, City &city, string &text);
string doBuild(City &c, const vector<string> &args);
string doUpgrade(City &c, const vector<string> &args);
string doDemolish(City &c, const vector<string> &args);
string doStep(City &c, const vector<string> &args);

void historyClear(History &h);
void historyRecord(History &h, const City &c);
bool historyRollback(History &h, City &c);

string doRank(const City &c, const vector<string> &args);

}  // namespace city

#endif
