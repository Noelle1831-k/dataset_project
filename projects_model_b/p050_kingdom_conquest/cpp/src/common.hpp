#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Args = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

struct CommandError {
    Status status;
    const char *code;
};

[[noreturn]] inline void fail(Status status, const char *code) {
    throw CommandError{status, code};
}

struct ParsedLine {
    bool blank = false;
    std::string command;
    Args args;
};

struct Province {
    i64 id;
    std::string name;
    i64 defense;
    i64 income;
    i64 loot;
};

struct BuildCost {
    i64 gold;
    i64 wood;
};

struct UnitCost {
    i64 gold;
    i64 food;
};

struct State {
    bool inited = false;
    i64 turn = 0;
    i64 gold = 0;
    i64 food = 0;
    i64 wood = 0;
    i64 pop = 0;
    i64 land = 0;
    std::vector<i64> owned;
    i64 farm = 0;
    i64 market = 0;
    i64 lumber = 0;
    i64 barracks = 0;
    i64 inf = 0;
    i64 arc = 0;
    i64 cav = 0;
    i64 wins = 0;
    i64 losses = 0;
    i64 marches = 0;
    i64 develops = 0;
    i64 steps = 0;
    i64 undos = 0;
};

extern const i64 RESOURCE_MAX;
extern const std::vector<Province> WORLD;
extern const std::map<std::string, BuildCost> BUILDING_COSTS;
extern const std::map<std::string, UnitCost> UNIT_COSTS;
extern const std::map<std::string, i64> UNIT_POWER;
extern const std::vector<std::string> DEVELOP_KINDS;
extern const std::vector<std::string> SORT_KEYS;

ParsedLine parseLine(const std::string &line);
i64 parseInt(const std::string &text);
std::string parseWord(const std::string &text);
bool hasKey(const Args &args, const std::string &key);
void onlyKeys(const Args &args, const std::vector<std::string> &allowed);
i64 intArg(const Args &args, const std::string &key);
i64 optInt(const Args &args, const std::string &key, i64 fallback);

State newState(i64 gold, i64 food, i64 wood, i64 pop, i64 land);
State cloneState(const State &state);
i64 troopTotal(const State &state);
i64 armyCapacity(const State &state);
const Province *provinceOf(i64 id);
bool isOwned(const State &state, i64 id);
i64 scoreOf(const State &state);
bool isDevelopKind(const std::string &kind);
bool isSortKey(const std::string &key);

class Registry {
public:
    State state;
    bool initialized() const;
    void start(i64 gold, i64 food, i64 wood, i64 pop, i64 land);
    bool owns(i64 tid) const;
    void annex(i64 tid, i64 extraLand);
    i64 troops() const;
    i64 capacity() const;
    i64 buildingCount() const;
    void bump(const std::string &counter);
    std::vector<Province> provinceRows() const;
};

class JournalLog {
public:
    explicit JournalLog(std::size_t limit = 200);
    void record(const std::string &op, const State &state);
    std::size_t depth() const;
    bool rollback(std::string &op, State &snapshot);
    std::vector<std::string> replayLabels() const;

private:
    std::size_t limit_;
    std::deque<std::pair<std::string, State>> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &repo, JournalLog &journal);
    std::vector<std::string> init(const Args &args);
    std::vector<std::string> develop(const Args &args);
    std::vector<std::string> march(const Args &args);
    std::vector<std::string> step(const Args &args);
    std::vector<std::string> undo(const Args &args);

private:
    Registry &repo_;
    JournalLog &journal_;
    void tick();
};

struct FilterQuery {
    std::string owned = "any";
    i64 minDef = 0;
    std::string sort = "def";
    i64 top = 0;
};

FilterQuery parseQuery(const Args &args);
std::vector<Province> selectProvinces(const State &state, const FilterQuery &query);
std::vector<std::string> renderFilter(const State &state, const Args &args);

struct DefenseStats {
    i64 count = 0;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 outliers = 0;
};

std::vector<Province> ownedRows(const State &state);
DefenseStats defenseStats(const std::vector<Province> &rows);
i64 topIncomeId(const std::vector<Province> &rows);
std::vector<std::string> renderReport(const State &state);

}  // namespace engine
