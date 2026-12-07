#ifndef APP_HPP
#define APP_HPP
#include <string>
#include <vector>
#include <cstddef>

const int MAX_SLOTS = 12;
const int MAX_LEVEL = 3;
const int MAX_HISTORY = 32;
const int BASE_POPULATION = 10;

namespace store {
struct TypeInfo {
    std::string name;
    int gold;
    int wood;
    int mana;
    int outGold;
    int outMana;
    int happy;
    int housing;
    int score;
};

struct Building {
    int id;
    std::string type;
    int slot;
    int level;
};

struct Town {
    bool initialized = false;
    int gold = 0;
    int wood = 0;
    int mana = 0;
    int turn = 0;
    int maxTurn = 0;
    int population = BASE_POPULATION;
    int happiness = 50;
    int peakPop = BASE_POPULATION;
    std::vector<Building> buildings;
};

struct Cost {
    int gold;
    int wood;
    int mana;
};

void resetTown(Town &town, int gold, int wood, int mana, int maxTurn);
Town cloneTown(const Town &town);
int typeIndex(const std::string &name);
std::string typeName(int index);
const TypeInfo *typeInfo(const std::string &name);
const TypeInfo *typeInfo(int index);
Building *findById(Town &town, int id);
const Building *findById(const Town &town, int id);
Building *findBySlot(Town &town, int slot);
int capacity(const Town &town);
Cost totalSpent(const Building &item);
Cost scaleCost(const TypeInfo &info, int factor);
bool canAfford(const Town &town, const Cost &cost);
}  // namespace store

namespace parser {
std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &text, int low, int high, int &value);
std::string commandKey(const std::vector<std::string> &tokens);
}  // namespace parser

namespace analytics {
int clamp(int value, int low, int high);
int happinessValue(const store::Town &town);
struct TownStats {
    int gold;
    int wood;
    int mana;
    int turn;
    int maxTurn;
    int population;
    int happiness;
    int peakPop;
    int buildings;
    int averageLevel;
    int totalScore;
    int topScore;
    int quests;
};
TownStats townStats(const store::Town &town);
}  // namespace analytics

namespace ranking {
bool adjacent(int left, int right);
int scoreOf(const store::Town &town, const store::Building &item);
struct RankRow {
    int id;
    int score;
};
std::vector<RankRow> rankRows(const store::Town &town, int limit);
int bestScore(const store::Town &town);
}  // namespace ranking

namespace query {
struct QueryRow {
    int id;
    std::string type;
    int slot;
    int level;
    int score;
};
std::vector<query::QueryRow> queryRows(const store::Town &town,
                                       const std::string &typeFilter,
                                       int minLevel);
}  // namespace query

namespace mutations {
enum Code {
    OK = 0,
    ARG = 1,
    TYPE = 2,
    SLOT = 3,
    DUP = 4,
    RESOURCE = 5,
    NOTFOUND = 6,
    MAXLEVEL = 7,
    LIMIT = 8
};
struct DemolishResult {
    int code;
    int refund;
};
struct TickResult {
    int code;
    store::Town town;
};
int build(store::Town &town, int id, const std::string &typeKey, int slot);
int upgrade(store::Town &town, int id);
DemolishResult demolish(store::Town &town, int id);
TickResult tick(store::Town &town, int turns);
}  // namespace mutations

namespace history {
struct History {
    std::vector<store::Town> snapshots;
};
void clear(History &history);
void push(History &history, const store::Town &snapshot);
bool undo(History &history, store::Town &restored);
int depth(const History &history);
}  // namespace history

#endif
