#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <iomanip>
#include <iostream>
#include <map>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Cost { i64 gold; i64 mana; i64 wood; };
struct Rates { i64 gold; i64 mana; i64 wood; i64 joy; };
struct Building {
    std::string id;
    std::string type;
    i64 tier = 0;
    i64 x = 0;
    i64 y = 0;
    i64 built_tick = 0;
    i64 invested_gold = 0;
    i64 invested_mana = 0;
    i64 invested_wood = 0;
};
struct TownState {
    i64 tick = 0;
    i64 gold = 0;
    i64 mana = 0;
    i64 wood = 0;
    i64 population = 0;
    i64 happiness = 0;
};
struct Snapshot {
    std::string operation;
    TownState state;
    std::vector<Building> buildings;
};
struct Line {
    std::string command;
    std::vector<std::string> tokens;
};

struct Registry {
    std::map<std::string, Building> items;
    std::map<std::pair<i64, i64>, std::string> cells;
    void reset(const std::vector<Building>& list = {});
    void add(const Building& item);
    bool remove(const std::string& id);
    const Building* find(const std::string& id) const;
    Building* find(const std::string& id);
    bool occupied(i64 x, i64 y) const;
    std::size_t count() const;
    std::vector<Building> all() const;
};

struct Journal {
    std::deque<Snapshot> records;
    void clear();
    void capture(const std::string& operation, const TownState& state,
                 const std::vector<Building>& buildings);
    std::size_t depth() const;
    std::optional<Snapshot> undo(i64 steps);
};

struct Engine {
    Registry registry;
    Journal journal;
    TownState state;
    bool ready = false;
    std::vector<std::string> reset(const std::map<std::string, std::string>& args);
    std::vector<std::string> build(const std::map<std::string, std::string>& args);
    std::vector<std::string> upgrade(const std::map<std::string, std::string>& args);
    std::vector<std::string> demolish(const std::map<std::string, std::string>& args);
    std::vector<std::string> step(const std::map<std::string, std::string>& args);
    std::vector<std::string> undo(const std::map<std::string, std::string>& args);
    void tick_once();
    std::string state_line(const std::string& prefix) const;
};

struct SearchOps {
    static std::vector<Building> filtered(const Registry& registry, const std::string& type,
                                          i64 tier);
    static std::vector<Building> ordered(std::vector<Building> rows, const std::string& key,
                                         bool descending);
    static std::vector<Building> leaderboard(const Registry& registry, i64 limit);
};

struct Metrics {
    static std::string summary(const Registry& registry, const TownState& state);
    static std::string inspect(const Building& item);
    static std::string list_row(i64 position, const Building& item);
    static std::string rank_row(i64 position, const Building& item);
    static std::string statistics(const std::vector<Building>& rows);
};

Line lex_split(const std::string& raw);
bool lex_pairs(const std::vector<std::string>& tokens,
               std::map<std::string, std::string>& out);
bool lex_int(const std::string& text, i64& out);
bool lex_id(const std::string& text, std::string& out);
bool lex_type(const std::string& text, std::string& out);
bool lex_extra(const std::map<std::string, std::string>& args,
               const std::set<std::string>& allowed, std::string& error);

const std::vector<std::string>& dom_types();
const Cost& dom_type_cost(const std::string& type);
Cost dom_build_cost(const std::string& type, i64 tier);
Cost dom_upgrade_cost(const std::string& type, i64 next_tier);
Building dom_make_building(const std::string& id, const std::string& type, i64 tier,
                           i64 x, i64 y, i64 tick, const Cost& cost);
i64 dom_value(const Building& item);
std::pair<i64, i64> dom_upkeep(const Building& item);
Rates dom_rates(const Building& item);
i64 dom_capacity(const std::vector<Building>& items);
i64 dom_prosperity(const TownState& state, const std::vector<Building>& items);

}  // namespace engine
