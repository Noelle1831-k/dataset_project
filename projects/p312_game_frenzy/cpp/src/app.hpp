#pragma once

#include <cstddef>
#include <map>
#include <string>
#include <vector>

struct Fighter {
    std::string fid;
    long long hp;
    long long maxHp;
    long long atk;
    long long defense;
    long long energy;
    long long score;
    long long kills;
    bool alive;

    Fighter();
    Fighter(const std::string &id, long long h, long long a, long long d);
    Fighter clone() const;
};

struct Weapon {
    long long mult;
    long long cost;
    long long unlock;
};

struct Snapshot {
    std::vector<Fighter> fighters;
    long long points;
    std::vector<std::string> unlocked;
};

struct World {
    std::vector<Fighter> fighters;
    long long points;
    std::vector<std::string> unlocked;
    std::vector<Snapshot> snapshots;

    World();
    void clear();
    Fighter *find(const std::string &fid);
    bool add(const Fighter &fighter);
    bool owns(const std::string &weapon) const;
    void unlock(const std::string &weapon);
};

const std::map<std::string, Weapon> &weapons();
constexpr long long START_POINTS = 10;
constexpr long long MAX_FIGHTERS = 128;

std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &token, long long &out);
bool validId(const std::string &token);
bool inRange(long long value, long long low, long long high);

void pushSnapshot(World &world);
long long undoSteps(World &world, long long steps);
std::string runUndo(World &world, long long steps);

std::string cmdInit(World &world, long long seed, long long count);
std::string cmdAdd(World &world, const std::string &fid, long long hp, long long atk, long long defense);
std::string cmdAct(World &world, const std::string &attackerId, const std::string &targetId, const std::string &weapon);
std::string cmdStep(World &world, long long ticks);
std::string cmdUnlock(World &world, const std::string &weapon);

std::string queryScan(World &world, const std::string &mode, long long low, long long high);
bool queryKnownMode(const std::string &mode);

std::string rankRun(World &world, long long limit);
long long bestScore(const World &world);

std::string summarize(const World &world);
long long medianOf(std::vector<long long> values);

std::string dispatchCommand(World &world, const std::vector<std::string> &tokens);
