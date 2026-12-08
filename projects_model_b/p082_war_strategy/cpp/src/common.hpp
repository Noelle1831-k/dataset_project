#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <exception>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok = 0,
    BadArg,
    BadRange,
    BadType,
    BadSyntax,
    Duplicate,
    NotFound,
    NoHistory,
    UnknownCmd,
    Internal
};

struct ProtocolError : public std::exception {
    Status status;
    std::string detail;
    ProtocolError(Status code, const std::string &text)
        : status(code), detail(text) {}
    const char *what() const noexcept override { return detail.c_str(); }
};

[[noreturn]] void fail(Status status, const std::string &detail);
std::string statusCode(Status status);

struct ParsedLine {
    bool present = false;
    std::string command;
    std::map<std::string, std::string> args;
};

ParsedLine parseLine(const std::string &line);
i64 decodeInt(const std::string &value, i64 low, i64 high);
i64 optionalInt(const std::map<std::string, std::string> &args,
                const std::string &key, i64 fallback, i64 low, i64 high);
i64 requiredInt(const std::map<std::string, std::string> &args,
                const std::string &key, i64 low, i64 high);
std::string textArg(const std::map<std::string, std::string> &args,
                    const std::string &key, size_t limit = 16);
void allowOnly(const std::map<std::string, std::string> &args,
               const std::set<std::string> &allowed);

struct Territory {
    std::string id;
    std::string owner;
    std::string terrain;
    i64 income = 0;
    i64 troops = 0;
    i64 defense = 0;
    i64 fort = 0;
    i64 develop = 0;
    i64 gold = 0;
};

const i64 MAX_GOLD = 100000000;
const std::set<std::string> TERRAIN_NAMES = {"plains", "hills", "forest", "coast"};

bool terrainExists(const std::string &terrain);
i64 defenseBp(const std::string &terrain);
i64 trainCost(const std::string &terrain);
i64 combatDefense(const Territory &territory);
Territory buildTerritory(const std::map<std::string, std::string> &args);

struct OwnerTotal {
    std::string owner;
    i64 territories = 0;
    i64 troops = 0;
    i64 income = 0;
    i64 gold = 0;
    i64 defense = 0;
    i64 fort = 0;
    i64 develop = 0;
};

struct OwnerScore : public OwnerTotal {
    i64 score = 0;
};

struct Registry {
    std::vector<Territory> items;
    void clear();
    bool has(const std::string &id) const;
    void add(const Territory &territory);
    Territory &require(const std::string &id);
    std::vector<Territory> allItems() const;
    std::vector<OwnerTotal> ownerTotals() const;
    void restore(const std::vector<Territory> &frameItems);
    size_t count() const;
};

struct JournalFrame {
    i64 turn = 0;
    std::vector<Territory> items;
};

struct Journal {
    std::deque<JournalFrame> frames;
    size_t capacity = 512;
    void capture(const Registry &registry, i64 turn);
    bool undo(const std::map<std::string, std::string> &args,
              JournalFrame &restored);
    void clear();
    size_t size() const;
};

struct OperationEngine {
    Registry registry;
    Journal journal;
    i64 turn = 0;

    std::string init(const std::map<std::string, std::string> &args);
    std::string registerTerritory(
        const std::map<std::string, std::string> &args);
    std::string mobilize(const std::map<std::string, std::string> &args);
    std::string march(const std::map<std::string, std::string> &args);
    Territory inspect(const std::map<std::string, std::string> &args);
    std::string rollback(const std::map<std::string, std::string> &args);
    void applyIncome();
};

std::vector<Territory> filterTerritories(
    const std::vector<Territory> &items,
    const std::map<std::string, std::string> &args);
std::vector<OwnerScore> leaderboard(
    const std::vector<OwnerTotal> &totals,
    const std::map<std::string, std::string> &args);

std::string territoryFields(const Territory &territory);
std::string renderInspect(const Territory &territory);
std::vector<std::string> renderFilter(const std::vector<Territory> &rows);
std::vector<std::string> renderLeaderboard(const std::vector<OwnerScore> &rows);
std::string renderStats(const std::vector<Territory> &items, size_t ownerCount);

}  // namespace engine
