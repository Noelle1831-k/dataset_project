#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <map>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

namespace engine {
using i64 = long long;
constexpr int MAX_INT = 1000000;
constexpr int MAX_REALMS = 8;
constexpr int MAX_ARMIES_PER_REALM = 8;
constexpr int MAX_RECRUIT = 20000;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Realm {
    string name;
    i64 gold = 0;
    i64 food = 0;
    i64 garrison = 0;
    string terrain;
    i64 conquered = 0;
    string status = "active";
};

struct Army {
    string ident;
    string realm;
    i64 troops = 0;
    string terrain;
    string status = "home";
};

struct Battle {
    bool victory = false;
    i64 attack = 0;
    i64 defence = 0;
    i64 losses = 0;
    i64 survivors = 0;
    i64 loot_gold = 0;
    i64 loot_food = 0;
    i64 defender_losses = 0;
};

struct Registry {
    vector<Realm> realms;
    vector<Army> armies;
    Realm *find_realm(const string &name);
    const Realm *find_realm(const string &name) const;
    Army *find_army(const string &ident);
    const Army *find_army(const string &ident) const;
    int count_realm_armies(const string &name) const;
    i64 living_troops(const string &name) const;
};

struct Revision {
    i64 step = 0;
    Registry state;
};

struct Journal {
    vector<Revision> entries;
    i64 current_step() const;
    void record(i64 step, const Registry &registry);
    bool restore(i64 step, Registry &out);
    bool replay(i64 step, Registry &out);
};

namespace lexer {
vector<string> tokenize(const string &line);
bool parse_pairs(const vector<string> &parts, map<string, string> &args);
bool parse_int(const string &value, i64 &out);
bool parse_name(const string &value);
bool parse_terrain(const string &value);
bool parse_sort(const string &value);
bool parse_status(const string &value);
bool accepts(const map<string, string> &args, const vector<string> &allowed,
             const vector<string> &required);
}

namespace domain {
Realm build_realm(const string &name, i64 gold, i64 food, i64 garrison,
                  const string &terrain);
Army build_army(const string &ident, const string &realm, i64 troops,
                const string &terrain);
i64 attack_power(i64 troops, const string &training, const string &target);
i64 defence_power(i64 garrison, const string &terrain);
Battle resolve_battle(const Army &army, const Realm &defender);
i64 realm_score(const Realm &realm, i64 living_troops);
}

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    string init_realm(const map<string, string> &args);
    string recruit(const map<string, string> &args);
    string march(const map<string, string> &args);
    string rollback(const map<string, string> &args);

private:
    i64 commit();
    Registry &registry_;
    Journal &journal_;
};

namespace search {
string select(const Registry &registry, const map<string, string> &args);
}

namespace metrics {
string report(const Registry &registry, const map<string, string> &args);
}

int run_cli();
}
