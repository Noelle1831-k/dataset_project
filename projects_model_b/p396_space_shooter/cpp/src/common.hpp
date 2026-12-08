#pragma once
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <deque>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
enum class Status { Ok, Syntax, BadArg, NotFound, Empty };

struct Ship {
    i64 x = 0, y = 0, power = 0, hull = 0, shield = 0;
    i64 fuel = 0, credits = 0, score = 0, kills = 0;
};

struct Enemy {
    std::string ident, kind;
    i64 x = 0, y = 0, hp = 0, max_hp = 0;
    std::string status;
};

struct Snapshot {
    Ship ship;
    std::map<std::string, Enemy> enemies;
    i64 spawned = 0;
    bool initialized = false;
};

struct Registry {
    Ship ship;
    std::map<std::string, Enemy> enemies;
    i64 spawned = 0;
    bool initialized = false;
    void reset(const Ship& next);
    bool add(const Enemy& enemy);
    Enemy *lookup(const std::string& ident);
    const Enemy *lookup(const std::string& ident) const;
    std::vector<Enemy> ordered() const;
    std::vector<Enemy> active_enemies() const;
    std::pair<i64, i64> counters() const;
    Snapshot snapshot() const;
    void restore(const Snapshot& snap);
};

struct Journal {
    explicit Journal(std::size_t cap = 128) : capacity(cap) {}
    std::size_t capacity;
    std::deque<Snapshot> entries;
    void clear();
    void record(const Snapshot& snap);
    bool rollback(Registry& registry, i64 steps);
    std::size_t depth() const;
};

struct ParseResult {
    bool blank = false;
    Status status = Status::Ok;
    std::string command;
    std::map<std::string, std::string> fields;
};

ParseResult parse_line(const std::string& line);
bool decode_int(const std::string& text, i64& value);
bool decode_word(const std::string& text, std::string& value);
std::string require_keys(const std::map<std::string, std::string>& fields,
                         const std::vector<std::string>& required,
                         const std::vector<std::string>& optional = {});

Ship build_ship(i64 power, i64 hull, i64 shield);
Enemy build_enemy(const std::string& ident, const std::string& kind,
                  i64 x, i64 y, i64 hp);
bool valid_kind(const std::string& kind);
bool valid_status(const std::string& status);
std::pair<i64, i64> kill_reward(const Enemy& enemy);

struct Engine {
    Engine(Registry& registry, Journal& journal) : reg(registry), journal(journal) {}
    Registry& reg;
    Journal& journal;
    std::vector<std::string> init(const std::map<std::string, std::string>& fields);
    std::vector<std::string> spawn(const std::map<std::string, std::string>& fields);
    std::vector<std::string> fire(const std::map<std::string, std::string>& fields);
    std::vector<std::string> move(const std::map<std::string, std::string>& fields);
    std::vector<std::string> upgrade(const std::map<std::string, std::string>& fields);
    std::vector<std::string> rollback(const std::map<std::string, std::string>& fields);
};

std::vector<Enemy> selected_enemies(const Registry& reg, const std::string& kind,
                                    const std::string& status, i64 minhp, bool use_kind,
                                    bool use_status);
std::vector<std::string> render_enemies(const Registry& reg,
                                        const std::map<std::string, std::string>& fields);
std::vector<std::string> render_top(const Registry& reg,
                                    const std::map<std::string, std::string>& fields);
std::vector<std::string> render_state(const Registry& reg);
std::vector<std::string> render_stats(const Registry& reg);
}  // namespace engine
