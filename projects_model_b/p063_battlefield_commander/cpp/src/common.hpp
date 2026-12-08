#pragma once

#include <algorithm>
#include <cstddef>
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

extern const std::map<std::string, i64> TERRAIN_FACTOR;
extern const std::map<std::string, i64> STANCE_FACTOR;
extern const std::vector<std::string> UNIT_TYPES;
extern const std::vector<std::string> STANCES;

i64 clamp(i64 value, i64 low, i64 high);
bool parseI64(const std::string &text, i64 &value);
bool inRange(i64 value, i64 low, i64 high);
bool validId(const std::string &text);
bool exactKeys(const std::map<std::string, std::string> &args,
               const std::vector<std::string> &required,
               const std::vector<std::string> &optional = {});
bool optionalInt(const std::map<std::string, std::string> &args,
                 const std::string &key, i64 low, i64 high, i64 &value, bool &present);

struct Lexed {
    bool ok = true;
    std::string code;
    std::string cmd;
    std::map<std::string, std::string> args;
};
Lexed lexLine(const std::string &line);

struct Squad {
    std::string id;
    std::string unit;
    i64 strength = 0;
    i64 sector = 0;
    std::string stance;
    i64 wins = 0;
    i64 losses = 0;
    i64 battles = 0;
    i64 score() const;
};

struct GameState {
    std::string terrain = "plains";
    i64 supplies = 0;
    i64 morale = 0;
    bool initialized = false;
    i64 battles = 0;
    i64 wins = 0;
    i64 losses = 0;
    void reset(const std::string &newTerrain, i64 newSupplies, i64 newMorale);
};

struct JournalEntry {
    std::string kind;
    GameState state;
    std::map<std::string, Squad> squads;
};

struct Result {
    bool ok = true;
    std::string code;
    std::map<std::string, std::string> data;
};

class Registry {
public:
    bool add(const Squad &squad);
    void clear();
    Squad *get(const std::string &id);
    std::size_t total() const;
    std::vector<Squad> all() const;
    std::vector<Squad> inSector(i64 sector) const;
    i64 sectorCount() const;
    std::map<std::string, Squad> snapshot() const;
    void restore(const std::map<std::string, Squad> &raw);
private:
    std::map<std::string, Squad> squads_;
};

class JournalLog {
public:
    void clear();
    void record(const std::string &kind, const GameState &state,
                const std::map<std::string, Squad> &squads);
    std::size_t depth() const;
    bool replay(int steps, JournalEntry &out);
private:
    std::vector<JournalEntry> entries_;
};

class OperationEngine {
public:
    OperationEngine(GameState &state, Registry &registry, JournalLog &journal);
    Result initialize(const std::string &terrain, i64 supplies, i64 morale);
    Result registerSquad(const std::string &id, const std::string &unit, i64 strength,
                         i64 sector, const std::string &stance);
    Result update(const std::string &id, bool hasStrength, i64 strength,
                  bool hasSector, i64 sector, bool hasStance, const std::string &stance);
    Result engage(i64 sector, i64 enemy);
    Result rollback(int steps);
private:
    void record(const std::string &kind);
    GameState &state_;
    Registry &registry_;
    JournalLog &journal_;
};

struct SquadFilter {
    bool hasType = false;
    bool hasStance = false;
    bool hasSector = false;
    bool hasMin = false;
    bool hasMax = false;
    std::string type;
    std::string stance;
    i64 sector = 0;
    i64 minStrength = 0;
    i64 maxStrength = 0;
};

std::vector<Squad> rankSquads(const std::vector<Squad> &squads, const std::string &mode);
std::vector<Squad> query(const std::vector<Squad> &squads, const SquadFilter &filter,
                         const std::string &mode, bool hasTop, int top);

struct ReportSummary {
    i64 squads = 0;
    i64 sectors = 0;
    i64 totalStrength = 0;
    i64 meanStrength = 0;
    i64 medianStrength = 0;
    i64 minStrength = 0;
    i64 maxStrength = 0;
    i64 avgScore = 0;
    std::string topId = "-";
    i64 topScore = 0;
    i64 battles = 0;
    i64 wins = 0;
    i64 losses = 0;
};

ReportSummary evaluateMetrics(const GameState &state, const std::vector<Squad> &squads);
std::string formatSquad(const Squad &squad);
std::string formatReport(const ReportSummary &summary);
std::string number(i64 value);
}  // namespace engine
