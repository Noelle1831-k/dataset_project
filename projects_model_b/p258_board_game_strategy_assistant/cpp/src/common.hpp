#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <initializer_list>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;
using Fields = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

struct CliError {
    Status status;
    std::string code;
};

enum class UnitStatus { Active, Routed };

struct Unit {
    std::string uid;
    char faction;
    i64 x;
    i64 y;
    i64 power;
    i64 supply;
    UnitStatus status;
};

struct Snapshot {
    std::string theater;
    i64 target;
    bool initialized;
    i64 mutations;
    std::vector<Unit> units;
};

struct LexLine {
    std::string command;
    Fields fields;
};

namespace lex {
std::vector<std::string> splitTokens(const std::string& raw);
LexLine parseLine(const std::string& raw);
i64 parseInt(const std::string& text, i64 low, i64 high);
std::string parseId(const std::string& text);
std::string parseToken(const std::string& text);
void requireFields(const Fields& fields, std::initializer_list<const char*> names);
i64 optionalInt(const Fields& fields, const std::string& name,
                i64 fallback, i64 low, i64 high);
std::string optionalToken(const Fields& fields, const std::string& name,
                          const std::string& fallback,
                          std::initializer_list<const char*> allowed);
}

namespace dom {
constexpr i64 kBoardMin = 0;
constexpr i64 kBoardMax = 100;
constexpr i64 kPowerMin = 1;
constexpr i64 kPowerMax = 1000;
constexpr i64 kSupplyMin = 0;
constexpr i64 kSupplyMax = 1000;
constexpr i64 kTargetMin = 1;
constexpr i64 kTargetMax = 10000;
Unit makeUnit(const std::string& uid, char faction, i64 x, i64 y,
              i64 power, i64 supply);
bool canAct(const Unit& unit);
UnitStatus statusForPower(i64 power);
const char* statusName(UnitStatus status);
std::string unitLine(const Unit& unit);
}

class Repository {
public:
    Repository();
    void reset(const std::string& theater, i64 target);
    void add(const Unit& unit);
    Unit* get(const std::string& uid);
    const Unit* get(const std::string& uid) const;
    bool exists(const std::string& uid) const;
    bool initialized() const;
    i64 mutations() const;
    void bumpMutations();
    i64 unitCount() const;
    std::vector<Unit> allUnits() const;
    std::vector<Unit> factionUnits(char faction) const;
    Snapshot snapshot() const;
    void restore(const Snapshot& image);

private:
    std::map<std::string, Unit> units_;
    std::string theater_;
    i64 target_;
    bool initialized_;
    i64 mutations_;
};

struct JournalEntry {
    std::string label;
    Snapshot state;
};

class JournalLog {
public:
    void clear();
    void record(const std::string& label, const Snapshot& state);
    i64 depth() const;
    bool rewind(i64 steps, Snapshot& restored);
    std::vector<std::string> labels() const;
    std::string lastLabel() const;
    void dropOldest(i64 count = 1);

private:
    std::vector<JournalEntry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Repository& repository, JournalLog& journal);
    std::vector<std::string> initialize(const Fields& fields);
    std::vector<std::string> deploy(const Fields& fields);
    std::vector<std::string> move(const Fields& fields);
    std::vector<std::string> engage(const Fields& fields);
    std::vector<std::string> rollback(const Fields& fields);

private:
    Repository& repo_;
    JournalLog& journal_;
};

class SearchService {
public:
    std::vector<std::string> filter(const Repository& repo,
                                    const Fields& fields) const;
};

struct Aggregate {
    i64 units;
    i64 active;
    i64 routed;
    i64 totalPower;
    i64 meanPower;
    i64 medianPower;
    i64 p90Power;
    i64 control;
};

class MetricsCalculator {
public:
    std::vector<std::string> report(const Repository& repo,
                                    const Fields& fields) const;
};

i64 medianValue(std::vector<i64> values);
i64 percentile90(std::vector<i64> values);
Aggregate analyzeUnits(const std::vector<Unit>& units);
std::string adviceLine(const Unit& unit, const std::vector<Unit>& allUnits);
bool compareUnits(const Unit& left, const Unit& right, const std::string& mode);
}
