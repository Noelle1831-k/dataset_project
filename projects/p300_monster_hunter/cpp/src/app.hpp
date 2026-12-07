#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

const int MAX_CAPACITY = 128;
const int MAX_UNDO = 128;
const long long MAX_ID = 1000000;
const int STATUS_ACTIVE = 0;
const int STATUS_HUNTED = 1;
const int STATUS_ESCAPED = 2;

struct Monster {
    int id;
    int zone;
    int threat;
    int hp;
    int reward;
    int status;
    int tracked;
};

struct Snapshot {
    std::vector<Monster> roster;
    long long totalReward;
    long long totalDamage;
    int tracks;
    int hunted;
    int escaped;
};

struct World {
    bool inited;
    int capacity;
    std::vector<Monster> roster;
    long long totalReward;
    long long totalDamage;
    int tracks;
    int hunted;
    int escaped;
    int undos;
    std::vector<Snapshot> history;
};

struct RankRow {
    int id;
    int threat;
    long long bounty;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &token, long long &out);
bool parseArgs(const std::vector<std::string> &tokens, std::size_t count,
               std::vector<long long> &out);
bool inRange(long long value, long long low, long long high);
std::vector<std::string> err(const std::string &code);

void initWorld(World &world);
void resetWorld(World &world, int capacity);
Monster *findMonster(World &world, int monsterId);
bool removeMonster(World &world, int monsterId);
int activeCount(const World &world);
long long activeHpTotal(const World &world);
int maxActiveThreat(const World &world);

Snapshot capture(const World &world);
void restore(World &world, const Snapshot &snapshot);
void record(World &world);
std::vector<std::string> rollback(World &world, int steps);

std::vector<std::string> handleAdd(World &world, const std::vector<std::string> &tokens);
std::vector<std::string> handleTrack(World &world, const std::vector<std::string> &tokens);
std::vector<std::string> handleStrike(World &world, const std::vector<std::string> &tokens);
std::vector<std::string> handleEscape(World &world, const std::vector<std::string> &tokens);

std::vector<Monster> activeMatches(const World &world, int zone, int minThreat);
void sortQueryRows(std::vector<Monster> &rows);
std::vector<std::string> handleQuery(World &world, const std::vector<std::string> &tokens);
std::vector<Monster> huntedRoster(const World &world);

long long bountyOf(const Monster &mon);
std::vector<RankRow> rankRows(const World &world, int limit);
std::vector<std::string> handleRank(World &world, const std::vector<std::string> &tokens);

long long integerMedian(std::vector<long long> values);
std::vector<long long> huntedBounties(const World &world);
long long meanActiveHp(const World &world);
std::string statsLine(const World &world);
std::vector<std::string> handleStats(World &world, const std::vector<std::string> &tokens);

std::vector<std::string> handleInit(World &world, const std::vector<std::string> &tokens);
std::vector<std::string> handleUndo(World &world, const std::vector<std::string> &tokens);
std::vector<std::string> dispatch(World &world, const std::vector<std::string> &tokens);
std::vector<std::string> runLines(const std::vector<std::string> &lines);
int main();
