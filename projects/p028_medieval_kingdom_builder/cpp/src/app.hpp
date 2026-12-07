#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int MAX_LEVEL = 5;
const int MAX_BUILDINGS = 64;
const int MAX_HISTORY = 32;
const int MAX_TICKS = 1000;
const long long VALUE_MAX = 1000000000LL;

struct Building {
    std::string name;
    std::string kind;
    long long level;
    long long invGold;
    long long invFood;
    long long invStone;
};

struct HistoryEntry {
    std::string label;
    long long tick;
    long long gold;
    long long food;
    long long stone;
    long long prestige;
    long long defense;
    long long army;
    std::vector<Building> rows;
};

struct Kingdom {
    long long gold;
    long long food;
    long long stone;
    long long prestige;
    long long defense;
    long long army;
    long long tick;
    std::vector<Building> buildings;
    std::vector<HistoryEntry> history;
};

typedef long long (*Scorer)(const Building &);

extern const char *const TYPE_NAMES[5];
extern const long long COST_TABLE[5][3];
extern const long long YIELD_TABLE[5][6];

std::vector<std::string> tokenize(const std::string &line);
bool isDigits(const std::string &text);
bool parsePositive(const std::string &token, long long &value);
bool isName(const std::string &token);
bool isType(const std::string &token);
int typeIndex(const std::string &token);
long long clampNonneg(long long value);

void initKingdom(Kingdom &kingdom, long long gold, long long food, long long stone);
const long long *costOf(const std::string &kind);
const long long *yieldOf(const std::string &kind);
int findBuilding(const Kingdom &kingdom, const std::string &name);
bool addBuilding(Kingdom &kingdom, const Building &building);
Building removeBuildingAt(Kingdom &kingdom, int index);
long long levelTotal(const Kingdom &kingdom);
long long countKind(const Kingdom &kingdom, const std::string &kind);
int kindOrder(const std::string &kind);

bool canPay(const Kingdom &kingdom, long long gold, long long food, long long stone);
void pay(Kingdom &kingdom, long long gold, long long food, long long stone);
std::string build(Kingdom &kingdom, const std::string &name, const std::string &kind);
void upgradeCost(const Building &building, long long &gold, long long &food, long long &stone);
std::string upgrade(Kingdom &kingdom, const std::string &name);
std::string demolish(Kingdom &kingdom, const std::string &name);
void advanceOne(Kingdom &kingdom);
void tick(Kingdom &kingdom, long long count);

void capture(Kingdom &kingdom, const std::string &label);
void dropLast(Kingdom &kingdom);
bool undo(Kingdom &kingdom, std::string &label);

long long buildingBase(const std::string &kind);
long long scoreBuilding(const Building &building);
std::vector<Building> ranked(const Kingdom &kingdom);
std::vector<std::string> rankLines(const Kingdom &kingdom, long long limit, Scorer scorer);
long long kingdomScore(const Kingdom &kingdom, Scorer scorer);

const Building *findTop(const std::vector<Building> &rows, Scorer scorer);
std::string stateLine(const Kingdom &kingdom, long long score);
std::vector<std::string> listLines(const Kingdom &kingdom, Scorer scorer);
std::vector<std::string> typeReportLines(const Kingdom &kingdom);

long long meanLevel(const Kingdom &kingdom);
std::vector<std::string> statsLines(const Kingdom &kingdom);

#endif
