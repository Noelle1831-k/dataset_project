#pragma once

#include <algorithm>
#include <cstdint>
#include <deque>
#include <exception>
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

class Error : public std::exception {
public:
    explicit Error(std::string codeValue) : code(std::move(codeValue)) {}
    const char* what() const noexcept override { return code.c_str(); }
    std::string code;
};

class LexError : public Error {
public:
    explicit LexError(const std::string& code) : Error(code) {}
};

class DomainError : public Error {
public:
    explicit DomainError(const std::string& code) : Error(code) {}
};

inline constexpr i64 HP_MAX = 200;
inline constexpr i64 AMMO_MAX = 50;
inline constexpr i64 ACC_MAX = 10000;
inline constexpr i64 BOUNTY_MAX = 1000000;

struct Combatant {
    std::string ident;
    std::string name;
    std::string role;
    i64 hp = 0;
    i64 ammo = 0;
    i64 acc = 0;
    i64 bounty = 0;
    std::string weapon = "revolver";
    i64 kills = 0;
    std::string status = "up";
    i64 score() const;
};

struct Snapshot {
    i64 turn = 0;
    std::map<std::string, Combatant> clones;
};

struct Counters {
    i64 entities = 0;
    i64 up = 0;
    i64 down = 0;
    i64 kills = 0;
    i64 bounty = 0;
};

struct Registry {
    std::unordered_map<std::string, Combatant> items;
    i64 turn = 0;
    void add(const Combatant& entity);
    Combatant* get(const std::string& ident);
    const Combatant* get(const std::string& ident) const;
    Combatant& require(const std::string& ident);
    Combatant remove(const std::string& ident);
    std::vector<Combatant> all() const;
    Snapshot snapshot() const;
    void restore(const Snapshot& image);
    Counters aggregate() const;
};

struct JournalEntry {
    std::string action;
    Snapshot image;
};

struct Journal {
    explicit Journal(std::size_t cap = 1200) : capacity(cap) {}
    std::size_t capacity;
    std::deque<JournalEntry> entries;
    void record(const std::string& action, const Snapshot& image);
    std::size_t size() const;
    i64 rollback(i64 steps, Registry& registry);
    std::vector<std::string> actions(std::size_t limit = 8) const;
    void clear();
};

struct Parsed {
    bool actionable = false;
    std::string command;
    std::map<std::string, std::string> args;
};

struct EngageResult {
    std::string attacker;
    std::string target;
    i64 shots = 0;
    i64 hits = 0;
    i64 damage = 0;
    i64 targetHp = 0;
    std::string status;
};

struct UpdateResult {
    std::string ident;
    std::string field;
    std::string value;
};

struct Summary {
    i64 count = 0;
    i64 up = 0;
    i64 meanHp = 0;
    i64 medianScore = 0;
    i64 p90Score = 0;
};

std::vector<std::string> lex_tokenize(const std::string& line);
Parsed lex_command(const std::string& line);
i64 lex_parse_int(const std::string& text, i64 low, i64 high);
void lex_require(const std::map<std::string, std::string>& args,
                 const std::vector<std::string>& required,
                 const std::vector<std::string>& optional = {});

std::string dom_lower(std::string value);
bool dom_is_role(const std::string& role);
bool dom_is_weapon(const std::string& weapon);
std::string dom_read_text(const std::map<std::string, std::string>& args,
                          const std::string& key);
i64 dom_read_int(const std::map<std::string, std::string>& args,
                 const std::string& key, i64 low, i64 high,
                 bool optional = false, i64 fallback = 0);
Combatant dom_build(const std::map<std::string, std::string>& args);
Combatant dom_clone(const Combatant& entity);
i64 dom_defense(const std::string& role);
std::string dom_norm_role(const std::string& role);
std::string dom_norm_weapon(const std::string& weapon);

uint32_t ops_checksum(const std::string& text);
i64 ops_hit_chance(const Combatant& attacker, const Combatant& target,
                   const std::string& weapon, const std::string& distance);
i64 ops_shot_damage(const Combatant& attacker, const Combatant& target,
                    const std::string& weapon, const std::string& distance);
Combatant ops_register(Registry& registry, Journal& journal,
                       const std::map<std::string, std::string>& args);
EngageResult ops_engage(Registry& registry, Journal& journal,
                       const std::map<std::string, std::string>& args);
UpdateResult ops_update(Registry& registry, Journal& journal,
                        const std::map<std::string, std::string>& args);
std::string ops_remove(Registry& registry, Journal& journal,
                       const std::map<std::string, std::string>& args);

std::vector<Combatant> srch_filter(const std::vector<Combatant>& entities,
                                   const std::map<std::string, std::string>& args);
std::vector<Combatant> srch_leaderboard(const std::vector<Combatant>& entities,
                                        const std::string& metric, i64 limit);
i64 srch_metric(const Combatant& entity, const std::string& metric);

i64 met_mean(const std::vector<i64>& values);
i64 met_median(std::vector<i64> values);
i64 met_percentile(std::vector<i64> values, i64 percent);
Summary met_summarize(const std::vector<Combatant>& entities);
std::string met_combatant(const Combatant& entity);
std::vector<std::string> met_filter(const std::vector<Combatant>& entities);
std::vector<std::string> met_leaderboard(const std::string& metric,
                                         const std::vector<Combatant>& entities);

int run_cli();

}  // namespace engine
