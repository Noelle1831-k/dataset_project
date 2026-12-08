#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct InputError {
    std::string code;
    explicit InputError(std::string value) : code(std::move(value)) {}
};

struct Unit {
    std::string uid;
    std::string side;
    std::string role;
    i64 hp = 0;
    i64 max_hp = 0;
    i64 atk = 0;
    i64 defense = 0;
    i64 spd = 0;
    i64 energy = 0;
    i64 guard = 0;
    Unit clone() const { return *this; }
};

struct Lexed {
    std::string command;
    std::map<std::string, std::string> fields;
};

struct Snapshot {
    i64 tick = 0;
    std::unordered_map<std::string, Unit> units;
};

struct Registry {
    std::unordered_map<std::string, Unit> items;
    void reset();
    bool add(const Unit &unit);
    Unit *get(const std::string &uid);
    bool remove(const std::string &uid);
    std::vector<Unit> all() const;
    Snapshot capture() const;
    void restore(const Snapshot &snapshot);
    int count() const;
    int count_side(const std::string &side, bool active_only) const;
};

struct Journal {
    std::deque<Snapshot> frames;
    explicit Journal(std::size_t capacity = 64) : limit(capacity) {}
    std::size_t limit;
    void clear();
    void record(i64 tick, const Registry &registry);
    bool undo(Snapshot &out);
    bool empty() const;
    std::size_t depth() const;
};

class Engine {
public:
    Registry registry;
    Journal journal;
    bool ready = false;
    std::string team_a = "BLUE";
    std::string team_b = "RED";
    i64 tick = 0;
    std::string init(const std::string &first, const std::string &second);
    std::string reg(const std::string &uid, const std::string &side, const std::string &role,
                    i64 hp, i64 atk, i64 defense, i64 spd);
    std::string act(const std::string &actor_id, const std::string &target_id, const std::string &skill);
    std::string undo();
    std::string winner() const;
    std::string status_line() const;
    std::vector<std::string> unit_lines() const;
};

std::vector<std::string> tokenize(const std::string &line);
Lexed decode_fields(const std::vector<std::string> &tokens);
i64 decode_int(const std::string &value, i64 low, i64 high);
std::vector<std::string> require_all(const std::map<std::string, std::string> &fields,
                                     const std::vector<std::string> &names);
void optional_fields(const std::map<std::string, std::string> &fields,
                     const std::vector<std::string> &names);
bool valid_identifier(const std::string &text);
bool known_role(const std::string &role);
bool known_skill(const std::string &skill);
Unit make_unit(const std::string &uid, const std::string &side, const std::string &role,
               i64 hp, i64 atk, i64 defense, i64 spd);
i64 role_bonus(const Unit &unit);
i64 effective_power(const Unit &unit, const std::string &skill);
i64 apply_damage(Unit &target, i64 raw);
i64 apply_heal(Unit &target, i64 amount);
std::string unit_label(const Unit &unit);
std::vector<Unit> filter_units(const std::vector<Unit> &units, const std::string &side,
                               const std::string &role);
i64 sort_value(const Unit &unit, const std::string &field);
std::vector<Unit> rank_units(const std::vector<Unit> &units, const std::string &field, i64 top);
struct Aggregate { i64 units = 0; i64 hp_total = 0; i64 hp_mean = 0; i64 hp_median = 0; i64 hp_p90 = 0; i64 energy_mean = 0; };
Aggregate aggregate(const std::vector<Unit> &units);
std::vector<std::string> render_report(const std::vector<Unit> &units, const std::string &field, i64 top);
} // namespace engine
