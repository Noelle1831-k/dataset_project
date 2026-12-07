#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdio>
#include <string>
#include <vector>

using StrVec = std::vector<std::string>;

constexpr int MAX_CAP = 200;
constexpr int MAX_TARGETS = 1000000;
constexpr int MAX_RANK = 200;
constexpr int HIT_THRESHOLD = 55;
constexpr int KILL_BONUS = 100;

struct Rifle {
    std::string name;
    int acc;
    int dmg;
    int rng;
};

struct Target {
    int id;
    std::string name;
    int dist;
    int priority;
    int hp;
    int maxHp;
    int shots;
    int hits;
    int score;
};

struct HistoryRec {
    int kind;
    int id;
    int hp;
    int shots;
    int hits;
    int score;
    int gscore;
    int gshots;
    int ghits;
};

struct Game {
    bool ready = false;
    std::string mission;
    int capacity = 0;
    int baseXp = 0;
    int shots = 0;
    int hits = 0;
    int score = 0;
    std::vector<Target> targets;
    std::vector<HistoryRec> history;
};

extern const int RIFLE_COUNT;
extern const Rifle RIFLES[];

StrVec splitTokens(const std::string &line);
bool parseIntStrict(const std::string &text, int &value);
bool inRange(int value, int lo, int hi);
bool parseName(const std::string &text);

int rifleIndex(const std::string &name);
Target *findTarget(Game &game, int id);
void addTarget(Game &game, const Target &target);
bool removeTarget(Game &game, int id);
int aliveCount(const Game &game);
int killedCount(const Game &game);
bool isFull(const Game &game);

StrVec cmdInit(Game &game, const StrVec &toks);
StrVec cmdSpawn(Game &game, const StrVec &toks);
int shotScore(int dist, int priority, int acc, int rng, int wind);
StrVec cmdShot(Game &game, const StrVec &toks);

void pushSpawn(Game &game, int id);
void pushShot(Game &game, const Target &target);
StrVec cmdUndo(Game &game, const StrVec &toks);

StrVec cmdQuery(Game &game, const StrVec &toks);
StrVec cmdStatus(Game &game, const StrVec &toks);

StrVec cmdRank(Game &game, const StrVec &toks);

int hitRateBp(int hits, int shots);
int medianScore(std::vector<int> scores);
int bestTarget(const Game &game);
StrVec buildStats(const Game &game);
StrVec cmdStats(Game &game, const StrVec &toks);

#endif
