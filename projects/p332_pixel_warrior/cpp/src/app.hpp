#ifndef P332_APP_HPP
#define P332_APP_HPP

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sstream>
#include <string>
#include <vector>

const int MAX_ENEMIES = 200;
const int MAX_LEVEL = 5;
const int HISTORY_LIMIT = 1024;
const long long START_ATK = 5;
const long long START_COINS = 200;

struct Enemy {
    std::string eid;
    std::string etype;
    long long hp;
    long long maxHp;
    long long atk;
    long long wave;
};

struct Snapshot {
    long long wave;
    long long hp;
    long long atk;
    long long score;
    long long coins;
    std::vector<Enemy> enemies;
    long long weapons[3];
};

struct Game {
    bool started;
    long long wave;
    long long maxWaves;
    long long hp;
    long long maxHp;
    long long atk;
    long long score;
    long long coins;
    std::vector<Enemy> enemies;
    long long weapons[3];
};

struct HistoryFrame {
    Snapshot snapshot;
    std::string verb;
};

struct UndoLog {
    std::vector<HistoryFrame> frames;
};

struct Outcome {
    bool ok;
    std::string error;
    std::vector<std::string> lines;
};

std::vector<std::string> splitTokens(const std::string &line);
bool parseInteger(const std::string &text, long long &value);
bool inRange(long long value, long long low, long long high);
bool validId(const std::string &text);
bool oneOf(const std::string &text, const std::vector<std::string> &allowed);

Outcome failure(const std::string &code);
Outcome success(const std::vector<std::string> &lines);

bool isKnownType(const std::string &text);
long long typeBase(const std::string &text);
int weaponIndex(const std::string &name);

Game makeGame();
void resetGame(Game &game, long long maxWaves, long long hp);
std::string modeOf(const Game &game);
int findIndex(const Game &game, const std::string &eid);
Enemy *findEnemy(Game &game, const std::string &eid);
bool addEnemy(Game &game, const Enemy &enemy);
bool removeEnemyAt(Game &game, int index);
Snapshot capture(const Game &game);
void restoreGame(Game &game, const Snapshot &snap);

void historyPush(UndoLog &log, const Snapshot &snap, const std::string &verb);
bool historyPop(UndoLog &log, Snapshot &snap, std::string &verb);
int historyDepth(const UndoLog &log);
void historyClear(UndoLog &log);

Outcome spawnEnemy(Game &game, const std::vector<std::string> &args);
Outcome strikeEnemy(Game &game, const std::vector<std::string> &args);
Outcome upgradeWeapon(Game &game, const std::vector<std::string> &args);
Outcome advanceWave(Game &game, const std::vector<std::string> &args);

std::vector<Enemy> collectEnemies(const Game &game, long long wave);
void orderForListing(std::vector<Enemy> &units);
Outcome listEnemies(const Game &game, const std::vector<std::string> &args);

long long threatOf(const Enemy &enemy);
bool rankBefore(const Enemy &left, const Enemy &right);
Outcome topEnemies(const Game &game, const std::vector<std::string> &args);

long long totalHp(const Game &game);
long long totalAtk(const Game &game);
long long maxThreat(const Game &game);
long long medianHp(const Game &game);
long long weaponTotal(const Game &game);
Outcome stateLines(const Game &game, int depth);
Outcome statsLines(const Game &game, int depth);

#endif
