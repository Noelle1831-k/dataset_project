#ifndef TACTICAL_COMMON_HPP
#define TACTICAL_COMMON_HPP

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <algorithm>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status {
    Ok = 0, Syntax, BadArg, State, Bounds, Dup, Full, NotFound, Occupied, Empty
};

constexpr int kMaxUnits = 64;
constexpr int kMaxHp = 999;
constexpr int kMaxAtk = 999;
constexpr int kMaxRange = 20;

struct Parsed {
    std::string command;
    std::map<std::string, std::string> args;

    bool has(const std::string &key) const;
    std::string get(const std::string &key, const std::string &fallback = "") const;
    bool only(const std::vector<std::string> &allowed) const;
    Status integer(const std::string &key, int &out, bool required,
                   int fallback, int low, int high) const;
};

struct Unit {
    std::string id;
    std::string side;
    std::string kind;
    int x = 0;
    int y = 0;
    int hp = 0;
    int atk = 0;
    int range = 0;
    std::string status = "active";

    bool active() const;
    std::string render() const;
};

struct SideTotal {
    i64 score = 0;
    int kills = 0;
    i64 damage = 0;
};

struct LeaderRow {
    std::string side;
    i64 score = 0;
    int kills = 0;
    i64 damage = 0;
    int active = 0;
};

struct Registry {
    bool initialized = false;
    int width = 0;
    int height = 0;
    std::unordered_map<std::string, Unit> units;
    std::array<SideTotal, 2> totals{};

    void initialize(int w, int h);
    void add(const Unit &unit);
    const Unit *get(const std::string &id) const;
    Unit *get(const std::string &id);
    bool full() const;
    int side_index(const std::string &side) const;
    std::string occupant_at(int x, int y, const std::string &exclude = "") const;
    int active_count(const std::string &side = "") const;
    LeaderRow score_line(const std::string &side) const;
    void restore(const Registry &snapshot);
};

class Journal {
public:
    void reset();
    int count() const;
    void record(const Registry &registry);
    bool rollback(Registry &registry, int steps);

private:
    std::deque<Registry> entries_;
};

struct Stats {
    int total = 0;
    int active = 0;
    int dead = 0;
    int avg_hp = 0;
    int median_hp = 0;
    int p90_hp = 0;
    int outliers = 0;
};

Status lex_parse_line(const std::string &line, Parsed &out);
Status dom_build_unit(const Parsed &parsed, Unit &out);
bool dom_valid_side(const std::string &side);
bool dom_valid_kind(const std::string &kind);
bool dom_valid_status(const std::string &status);
int dom_move_limit(const std::string &kind);
int dom_manhattan(int ax, int ay, int bx, int by);
int dom_damage(const Unit &attacker, int distance);

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    Status handle(const Parsed &parsed, std::vector<std::string> &lines);

private:
    Registry &registry_;
    Journal &journal_;
    Status init(const Parsed &parsed, std::vector<std::string> &lines);
    Status deploy(const Parsed &parsed, std::vector<std::string> &lines);
    Status move(const Parsed &parsed, std::vector<std::string> &lines);
    Status strike(const Parsed &parsed, std::vector<std::string> &lines);
    Status rollback(const Parsed &parsed, std::vector<std::string> &lines);
};

Status srch_units_report(Registry &registry, const Parsed &parsed,
                         std::vector<std::string> &lines);
Status srch_leaderboard(Registry &registry, const Parsed &parsed,
                        std::vector<std::string> &lines);

class MetricsCalculator {
public:
    Stats compute(const std::vector<Unit> &units) const;
    std::string top_side(const Registry &registry) const;
    Status stats_report(Registry &registry, const Parsed &parsed,
                        std::vector<std::string> &lines) const;
};

Status met_dispatch_report(Registry &registry, const Parsed &parsed,
                           std::vector<std::string> &lines);

std::string status_code(Status status);

}  // namespace engine

#endif
