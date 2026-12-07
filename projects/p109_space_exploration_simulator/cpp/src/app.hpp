#ifndef P109_APP_HPP
#define P109_APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

using namespace std;

struct Planet {
    int id;
    string name;
    int dist;
    int def;
    int yield;
};

struct ShipClass {
    string name;
    int cost;
    int hull;
    int power;
};

struct Tech {
    string name;
    int cost;
    int bonus;
};

struct Ship {
    int id;
    int cls;
    int hull;
};

struct Colony {
    int pid;
    int sid;
    int pop;
};

struct Snapshot {
    long long credits;
    long long fuel;
    int tick;
    int tech[4];
    vector<Ship> ships;
    vector<Colony> colonies;
};

struct Game {
    bool ready;
    long long credits;
    long long fuel;
    int tick;
    int tech[4];
    vector<Ship> ships;
    vector<Colony> colonies;
    vector<Snapshot> past;
};

const vector<Planet> &planetCatalog();
const vector<ShipClass> &shipCatalog();
const vector<Tech> &techCatalog();
const Planet *findPlanet(int pid);
const ShipClass *findShipClass(int cls);
int techLevel(const Game &game, int tid);
int shipPower(const Game &game, const Ship &ship);
long long colonyIncome(const Colony &colony);
long long totalIncome(const Game &game);
long long totalPop(const Game &game);
long long totalPower(const Game &game);
void resetGame(Game &game, long long credits, long long fuel);
Ship *findShip(Game &game, int sid);
const Ship *findShip(const Game &game, int sid);
Colony *findColony(Game &game, int pid);
const Colony *findColony(const Game &game, int pid);
Snapshot makeSnapshot(const Game &game);
void restoreSnapshot(Game &game, const Snapshot &snap);

vector<string> tokenize(const string &line);
string toUpper(const string &token);
bool parseInt(const string &token, int low, int high, int &out);
int classIndex(const string &token);

void pushHistory(Game &game);
string cmdUndo(Game &game);

string cmdBuild(Game &game, const vector<string> &tokens);
string cmdResearch(Game &game, const vector<string> &tokens);
string cmdColony(Game &game, const vector<string> &tokens);
string cmdRaid(Game &game, const vector<string> &tokens);

vector<Ship> rankShips(const Game &game, const vector<Ship> &ships);
vector<Ship> topShips(const Game &game, const vector<Ship> &ships, int limit);
vector<Colony> rankColonies(const vector<Colony> &colonies);

vector<string> cmdQuery(Game &game, const vector<string> &tokens);
string statsLine(const Game &game);

#endif
