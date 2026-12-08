#pragma once

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {

using i64 = long long;

constexpr int MAX_ZONES = 8;
constexpr int MAX_UNITS = 32;
constexpr i64 STR_MIN = 1;
constexpr i64 STR_MAX = 999;
constexpr i64 MORALE_MAX = 100;
constexpr i64 MOVE_MORALE_FLOOR = 20;
constexpr i64 ADVANCE_LOW_STR = 25;
constexpr i64 COUNTER_DIVISOR = 4;
constexpr size_t JOURNAL_CAPACITY = 64;
constexpr size_t MAX_TOKEN_LEN = 24;

enum class Status { Ok = 0, BadArg, NotFound, Empty };

struct Unit {
    std::string uid;
    int seq = 0;
    std::string side;
    std::string cls;
    i64 strength = 0;
    i64 morale = 0;
    int zone = 0;
    bool active = true;
};

struct Snapshot {
    int zones = 0;
    i64 tick = 0;
    int nextSeq = 1;
    std::vector<Unit> units;
};

struct Field {
    std::string key;
    std::string value;
};

class EngineError {
public:
    std::string code;
    explicit EngineError(const std::string &code) : code(code) {}
};

i64 clampValue(i64 value, i64 low, i64 high);
std::vector<std::string> splitLine(const std::string &line);
bool isIntegerToken(const std::string &text);
i64 decodeInt(const std::string &text, i64 low, i64 high);
std::string decodeEnum(const std::string &text, const std::vector<std::string> &allowed);
std::vector<Field> parseFields(const std::vector<std::string> &tokens,
                               const std::vector<std::string> &allowed);
std::string requireField(const std::vector<Field> &fields, const std::string &key);

Unit buildUnit(int seq, const std::vector<Field> &fields);
std::string renderUnit(const Unit &unit);
i64 matchupMultiplier(const std::string &attackerCls, const std::string &defenderCls);

class Registry {
public:
    int zones = 0;
    i64 tick = 0;
    int nextSeq = 1;
    std::vector<Unit> units;

    void reset(int zoneCount);
    bool initialized() const;
    size_t size() const;
    void append(const Unit &unit);
    Unit *find(const std::string &uid);
    Unit &requireUnit(const std::string &uid);
    std::vector<Unit> activeUnits() const;
    int activeCount() const;
    i64 totalStr(const std::string *side) const;
    i64 totalMorale(const std::string *side) const;
    int zoneCount(int zone) const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
};

class JournalLog {
public:
    explicit JournalLog(size_t capacity = JOURNAL_CAPACITY);
    void clear();
    void record(const Snapshot &snapshot);
    bool pop(Snapshot &out);
    size_t depth() const;
    bool empty() const;
    size_t remaining() const;

private:
    size_t capacity_;
    std::deque<Snapshot> entries_;
};

class OperationEngine {
public:
    Registry &registry;
    JournalLog &journal;

    OperationEngine(Registry &registry, JournalLog &journal);
    std::vector<std::string> initialize(const std::vector<std::string> &args);
    std::vector<std::string> deploy(const std::vector<std::string> &args);
    std::vector<std::string> move(const std::vector<std::string> &args);
    std::vector<std::string> strike(const std::vector<std::string> &args);
    std::vector<std::string> advance(const std::vector<std::string> &args);
    std::vector<std::string> undo(const std::vector<std::string> &args);

private:
    void ready() const;
};

std::vector<Unit> filterUnits(const std::vector<Unit> &units, const std::string *side,
                             int zone, const std::string *uid);
bool unitBefore(const Unit &left, const Unit &right);
void sortUnits(std::vector<Unit> &units);
std::vector<Unit> topK(const std::vector<Unit> &units, int limit);
const Unit *strongest(const std::vector<Unit> &units);
i64 meanValue(const std::vector<i64> &values);
i64 lowerMedian(const std::vector<i64> &values);
int readyCount(const std::vector<Unit> &units);
std::vector<std::string> boardDigest(const Registry &registry);
std::vector<std::string> renderUnits(const std::vector<Unit> &units);

}  // namespace engine
