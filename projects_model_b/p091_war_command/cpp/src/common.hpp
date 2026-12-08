#pragma once
// Shared declarations for the namespace-oriented War Command engine.
#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cinttypes>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

inline const std::string INFANTRY = "infantry";
inline const std::string CAVALRY = "cavalry";
inline const std::string ARTILLERY = "artillery";
inline const std::string GARRISON = "garrison";
inline const std::string MARCHING = "marching";
inline const std::string FORTIFIED = "fortified";
inline const std::string ENGAGED = "engaged";

enum class Status { Ok = 0, BadArg, NotFound, Empty };
enum class Posture { Garrison, Marching, Fortified, Engaged };

struct Unit {
    std::string uid;
    std::string kind;
    i64 power = 0;
    i64 upkeep = 0;
    std::string sector;
    Posture status = Posture::Garrison;
};

struct World {
    bool initialized = false;
    i64 supply = 0;
    i64 capacity = 0;
    i64 tick = 0;
};

struct Parsed {
    bool present = false;
    std::string command;
    std::map<std::string, std::string> args;
    std::string error;
};

struct Outcome {
    bool ok = false;
    std::vector<std::string> lines;
};

std::string lower_ascii(const std::string &text);
std::string posture_name(Posture value);
bool posture_valid(const std::string &text);
bool type_valid(const std::string &kind);
Outcome outcome_ok(std::vector<std::string> lines);
Outcome outcome_error(const std::string &code);

Parsed lex_parse_line(const std::string &raw);
bool lex_parse_int(const std::string &text, i64 low, i64 high, i64 &value);
bool lex_valid_id(const std::string &text);
bool lex_valid_sector(const std::string &text);
std::string lex_require_keys(const Parsed &parsed,
                             const std::vector<std::string> &required,
                             const std::vector<std::string> &optional = {});

Unit dom_build_unit(const std::string &uid, const std::string &kind, i64 power,
                    i64 upkeep, const std::string &sector);
i64 dom_battle_score(const Unit &unit, bool attacking);
void dom_after_battle(Unit &winner, const Unit &loser);
std::string dom_render_unit(const Unit &unit);

class Registry {
public:
    void clear();
    bool add(const Unit &unit);
    Unit *find(const std::string &uid);
    const Unit *find(const std::string &uid) const;
    bool remove(const std::string &uid);
    std::vector<const Unit *> all() const;
    i64 count() const;
    i64 total_upkeep() const;
    i64 total_power() const;
    i64 count_status(Posture status) const;
    std::map<std::string, i64> status_counts() const;
    std::map<std::string, Unit> snapshot() const;
    void restore(const std::map<std::string, Unit> &saved);
private:
    std::map<std::string, Unit> units_;
};

class JournalLog {
public:
    explicit JournalLog(std::size_t limit = 32);
    void clear();
    std::size_t depth() const;
    void record(const World &world, const Registry &registry);
    bool restore_last(i64 steps, World &world, Registry &registry);
    Outcome rollback(const Parsed &parsed, World &world, Registry &registry);
private:
    struct Snapshot { World world; std::map<std::string, Unit> units; };
    std::deque<Snapshot> history_;
    std::size_t limit_;
};

class OperationEngine {
public:
    OperationEngine(World &world, Registry &registry, JournalLog &journal);
    Outcome init(const Parsed &parsed);
    Outcome deploy(const Parsed &parsed);
    Outcome order(const Parsed &parsed);
private:
    Outcome fail(const std::string &code) const;
    void record();
    World &world_;
    Registry &registry_;
    JournalLog &journal_;
};

Status srch_select(const Registry &registry, const Parsed &parsed,
                   std::vector<const Unit *> &units, std::string &error);
std::vector<std::string> srch_render(const std::vector<const Unit *> &units);

struct Metrics {
    i64 units = 0;
    i64 power_total = 0;
    i64 power_mean = 0;
    i64 power_median = 0;
    i64 power_p90 = 0;
    i64 power_max = 0;
    i64 upkeep_total = 0;
    i64 supply_left = 0;
    i64 tick = 0;
    i64 garrison = 0;
    i64 marching = 0;
    i64 fortified = 0;
    i64 engaged = 0;
};

Metrics met_calculate(const World &world, const Registry &registry);
std::string met_render(const World &world, const Registry &registry);
}  // namespace engine
