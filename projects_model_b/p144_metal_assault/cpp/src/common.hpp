#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cmath>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status {
    Ok = 0, Syntax, BadInt, Range, BadId, BadRole, Duplicate, Full,
    NotFound, SameId, Kia, TargetDown, Unknown, BadField, BadValue, Empty
};

struct Unit {
    std::string eid;
    std::string role;
    i64 hp = 0;
    i64 atk = 0;
    i64 kills = 0;
    std::string status = "ACTIVE";
};

struct RegistrySnapshot {
    i64 capacity = 64;
    std::vector<Unit> rows;
};

struct OpResult {
    bool ok = false;
    Status status = Status::Ok;
    std::vector<std::string> lines;
};

struct Counts {
    i64 total = 0;
    i64 active = 0;
    i64 kia = 0;
};

class Registry {
public:
    explicit Registry(i64 capacity = 64);
    void reset(i64 nextCapacity = 64);
    Unit *get(const std::string &eid);
    bool add(const Unit &unit);
    bool remove(const std::string &eid);
    std::vector<Unit> ordered() const;
    Counts counts() const;
    RegistrySnapshot snapshot() const;
    void restore(const RegistrySnapshot &snap);
    i64 capacity() const;
    i64 count() const;
private:
    i64 capacity_;
    std::map<std::string, Unit> units_;
};

class JournalLog {
public:
    void clear();
    void record(const Registry &registry);
    i64 remaining() const;
    i64 undo(Registry &registry, i64 steps);
private:
    std::vector<RegistrySnapshot> records_;
};

class OperationEngine {
public:
    std::vector<std::string> init(i64 capacity);
    OpResult registerUnit(const std::string &eid, const std::string &role,
                          i64 hp, i64 atk);
    OpResult engage(const std::string &attackerId, const std::string &targetId,
                    i64 power);
    OpResult removeUnit(const std::string &eid);
    std::vector<std::string> rollback(i64 steps);
    Registry &registry();
private:
    Registry repo_;
    JournalLog journal_;
};

std::vector<Unit> filterByRole(const std::vector<Unit> &units,
                               const std::string &role, bool useRole);
bool rankLess(const Unit &left, const Unit &right);
std::vector<Unit> topUnits(std::vector<Unit> units, i64 limit);

i64 meanFloor(i64 total, i64 count);
i64 medianLower(std::vector<i64> values);
std::string summaryLine(const std::vector<Unit> &units);
std::vector<std::string> reportLines(const std::vector<Unit> &units, i64 top);

std::vector<std::string> splitTokens(const std::string &line);
Status parseI64(const std::string &token, i64 low, i64 high, i64 &value);
bool validId(const std::string &token);
bool roleValue(const std::string &text, std::string &role);
Status parseOptions(const std::vector<std::string> &tokens,
                    const std::vector<std::string> &allowed,
                    std::map<std::string, std::string> &fields);

i64 roleBonus(const std::string &role);
Unit makeUnit(const std::string &eid, const std::string &role, i64 hp, i64 atk);
i64 scoreUnit(const Unit &unit);
void applyDamage(Unit &unit, i64 damage);
bool isAlive(const Unit &unit);

std::string statusCode(Status status);
}  // namespace engine
