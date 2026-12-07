#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

const int MAX_ENEMIES = 64;
const int MAX_HISTORY = 64;
const int MAX_TICKS = 50;
const int MAX_HP = 1000;
const int MAX_AMMO = 999;
const int MAX_ARMOR = 500;
const int MAX_ENEMY_HP = 9999;
const int MAX_THREAT = 999;

struct WeaponInfo {
    std::string name;
    int power;
    int cost;
    int reward;
};

struct TypeInfo {
    std::string name;
    int weak;
    int reward;
};

extern const WeaponInfo WEAPON_TABLE[3];
extern const TypeInfo TYPE_TABLE[4];

struct Enemy {
    std::string id;
    std::string etype;
    int hp = 0;
    int maxHp = 0;
    int threat = 0;
    bool alive = true;
    int spawned = 0;
    int order = 0;
};

struct Snapshot {
    std::string label;
    int hp = 0;
    int maxHp = 0;
    int ammo = 0;
    int ammoCap = 0;
    int armor = 0;
    std::string weapon;
    int cover = 0;
    int tick = 0;
    int score = 0;
    int kills = 0;
    int shots = 0;
    std::string status;
    std::vector<Enemy> enemies;
};

struct App {
    bool init = false;
    int hp = 0;
    int maxHp = 0;
    int ammo = 0;
    int ammoCap = 0;
    int armor = 0;
    std::string weapon = "PISTOL";
    int cover = 0;
    int tick = 0;
    int score = 0;
    int kills = 0;
    int shots = 0;
    std::string status = "ACTIVE";
    std::vector<Enemy> enemies;
    std::vector<Snapshot> history;
};

std::vector<std::string> tokenize(const std::string &line);
std::string tokenUpper(const std::string &tok);
bool parseInteger(const std::string &tok, long long &value);
bool parseRange(const std::string &tok, int low, int high, int &value);
bool validId(const std::string &tok);
bool validType(const std::string &tok);
bool isCommand(const std::string &tok);

const WeaponInfo *findWeapon(const std::string &name);
const TypeInfo *findType(const std::string &name);
Enemy *findEnemy(App &app, const std::string &id);
int findIndex(App &app, const std::string &id);
int aliveCount(const App &app);
int deadCount(const App &app);
int totalThreat(const App &app);
bool canSpawn(const App &app);
void copyState(const App &app, Snapshot &snap);
void restoreState(App &app, const Snapshot &snap);

void pushHistory(App &app, const std::string &label);
std::string cmdUndo(App &app, const std::vector<std::string> &args);

std::string cmdInit(App &app, const std::vector<std::string> &args);
std::string cmdSpawn(App &app, const std::vector<std::string> &args);
std::string cmdEngage(App &app, const std::vector<std::string> &args);
std::string cmdCover(App &app, const std::vector<std::string> &args);
std::string cmdStep(App &app, const std::vector<std::string> &args);
std::string cmdDespawn(App &app, const std::vector<std::string> &args);

bool matchFilters(const Enemy &enemy, const std::string &mode,
                  const std::string &etype, int low, int high);
std::string formatEnemy(const Enemy &enemy);
std::string cmdList(App &app, const std::vector<std::string> &args);
std::string cmdQuery(App &app, const std::vector<std::string> &args);

bool rankCompare(const Enemy &a, const Enemy &b);
std::vector<Enemy> orderLive(const App &app);
std::string cmdRank(App &app, const std::vector<std::string> &args);

int integerMean(const std::vector<int> &values);
int lowerMedian(const std::vector<int> &values);
int topThreat(const App &app);
int killBasisPoints(const App &app);
std::string cmdStats(App &app, const std::vector<std::string> &args);

std::string dispatch(App &app, const std::string &cmd,
                     const std::vector<std::string> &args);

#endif
