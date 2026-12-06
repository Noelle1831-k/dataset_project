#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using ll = long long;

struct Kingdom {
    std::string id;
    std::string name;
    std::string terrain;
    ll gold = 0;
    ll food = 0;
    ll wood = 0;
    ll army = 0;
    ll farms = 0;
    ll mines = 0;
    ll mills = 0;
    ll barracks = 0;
    ll prestige = 0;
    bool alive = true;
    ll score() const;
    ll defense() const;
};

struct SnapshotRow {
    std::string id;
    Kingdom state;
};

struct Snapshot {
    std::vector<SnapshotRow> rows;
    ll tick = 0;
    ll battles = 0;
    ll conquests = 0;
};

struct Store {
    std::map<std::string, Kingdom> kingdoms;
    ll tick = 0;
    ll battles = 0;
    ll conquests = 0;
    Kingdom *find(const std::string &id);
    const Kingdom *find(const std::string &id) const;
    void put(const Kingdom &kingdom);
    std::vector<std::string> ids() const;
    std::vector<std::string> alive_ids() const;
    Snapshot capture() const;
    void restore(const Snapshot &snap);
};

struct History {
    std::vector<Snapshot> frames;
    ll recorded = 0;
    void push(const Snapshot &snap);
    std::string undo(Store &store, ll steps);
    std::size_t depth() const;
    ll total() const;
};

namespace parser {
std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, ll *out);
std::string parse_enum(const std::string &text, const std::vector<std::string> &allowed);
bool valid_name(const std::string &text);
}  // namespace parser

namespace mutations {
std::string add_kingdom(Store &store, const std::string &id, const std::string &name,
                        const std::string &terrain, ll gold, ll food, ll wood, ll army);
std::string build(Store &store, const std::string &id, const std::string &kind, ll count);
std::string train(Store &store, const std::string &id, const std::string &unit, ll units);
std::string battle(Store &store, const std::string &attacker_id, const std::string &defender_id, ll units);
std::string tick(Store &store, ll turns);
}  // namespace mutations

namespace query {
std::string detail_line(const Kingdom &kingdom);
std::string state(const Store &store, const std::string &id, bool with_id);
ll terrain_count(const Store &store, const std::string &terrain);
bool richest(const Store &store, const std::string &key, ll *value, std::string *id);
}  // namespace query

namespace ranking {
int compare(const Kingdom &left, const Kingdom &right);
std::string rank(const Store &store, ll limit);
const Kingdom *leader(const Store &store);
}  // namespace ranking

namespace analytics {
ll median(std::vector<ll> values);
std::string stats(const Store &store, ll undo_depth, ll undo_total);
}  // namespace analytics

bool terrain_valid(const std::string &name);
void terrain_mods(const std::string &name, ll mods[5]);
bool building_kind(const std::string &name);
void build_cost(const std::string &kind, ll *gold, ll *wood);
bool unit_kind(const std::string &name);
void unit_cost(const std::string &name, ll *gold, ll *food, ll *wood, ll *strength);

#endif
