#ifndef DUNGEON_COMMON_HPP
#define DUNGEON_COMMON_HPP

#include <algorithm>
#include <cstddef>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using Values = std::map<std::string, std::string>;

enum class LifeStatus { Active, Wounded, Fallen };

struct Hero {
    std::string id;
    std::string cls;
    i64 hp = 0;
    i64 max_hp = 0;
    i64 atk = 0;
    i64 def = 0;
    i64 gold = 0;
    i64 floor = 0;
    i64 turns = 0;
    i64 kills = 0;
    i64 score = 0;
    LifeStatus status = LifeStatus::Active;
};

extern const std::vector<std::string> kClasses;
extern const std::vector<std::string> kStatuses;
extern const std::vector<std::string> kActions;
extern const std::vector<std::string> kSorts;
extern const std::map<std::string, std::pair<i64, i64>> kLimits;

bool lex_tokenize(const std::string &line, std::vector<std::string> &tokens);
bool lex_split_pair(const std::string &token, std::string &key, std::string &value);
bool lex_to_int(const std::string &text, i64 low, i64 high, i64 &out);
bool lex_unpack(const std::vector<std::string> &tokens,
                const std::vector<std::string> &allowed,
                const std::vector<std::string> &required, Values &values);
std::string lex_normalized(const std::string &text);
std::string lex_command(const std::vector<std::string> &commands,
                        const std::vector<std::string> &tokens);

bool dom_valid_id(const std::string &id);
LifeStatus dom_status_for(i64 hp, i64 max_hp);
std::string dom_status_name(LifeStatus status);
bool dom_parse_status(const std::string &text, LifeStatus &status);
i64 dom_score(const Hero &hero);
void dom_refresh(Hero &hero);
Hero dom_make(const std::string &id, const std::string &cls, i64 hp, i64 atk,
              i64 def, i64 gold, i64 floor);

class Registry {
public:
    bool add(const Hero &hero);
    bool find(const std::string &id, Hero &out) const;
    void replace(const Hero &hero);
    std::size_t count() const;
    std::vector<Hero> ordered() const;
    void note_action();
    void note_rollback();
    i64 registrations() const { return registrations_; }
    i64 actions() const { return actions_; }
    i64 rollbacks() const { return rollbacks_; }
private:
    std::unordered_map<std::string, Hero> heroes_;
    i64 registrations_ = 0;
    i64 actions_ = 0;
    i64 rollbacks_ = 0;
};

class Journal {
public:
    void record(const Hero &hero);
    bool replay(const std::string &id, i64 steps, Hero &out);
    std::size_t depth(const std::string &id) const;
private:
    std::map<std::string, std::vector<Hero>> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal)
        : registry_(registry), journal_(journal) {}
    std::string register_hero(const Values &values, const std::string &id);
    std::string act(const Values &values, const std::string &id);
    std::string rollback(const std::string &id, bool valid_steps, i64 steps);
private:
    Registry &registry_;
    Journal &journal_;
};

std::vector<Hero> srch_matching(const std::vector<Hero> &heroes,
                                const std::string &cls, bool use_status,
                                LifeStatus status, bool use_min, i64 min_score,
                                bool use_max, i64 max_hp);
std::vector<Hero> srch_leaderboard(const std::vector<Hero> &heroes, i64 top,
                                   const std::string &field);

struct Stats {
    i64 n = 0;
    i64 sum = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 mad = 0;
    i64 outliers = 0;
    i64 min = 0;
    i64 max = 0;
};

Stats met_calculate(const std::vector<Hero> &heroes);
std::string met_hero(const Hero &hero);
std::string met_rank(i64 index, const Hero &hero);
std::string met_report(const Hero &hero);
std::string met_stats(const Stats &stats);
}
#endif
