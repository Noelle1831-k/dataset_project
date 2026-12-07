#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <deque>
#include <initializer_list>
#include <string>
#include <utility>
#include <vector>

#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

namespace engine {

using i64 = long long;

enum class Status {
    Ok,
    Syntax,
    BadArg,
    Range,
    DupId,
    NoHero,
    HeroFallen,
    Wall,
    Insufficient,
    NoHistory,
};

enum class ThreatKind { Goblin, Wraith, Golem };

struct Hero {
    std::string id;
    i64 hp = 0;
    i64 power = 0;
    i64 armor = 0;
    i64 cell = 0;
    i64 kills = 0;
    i64 score = 0;
    i64 moves = 0;
    bool fallen = false;
};

struct Command {
    std::string verb;
    std::vector<std::pair<std::string, std::string>> params;
};

struct Registry {
    std::vector<Hero> heroes;

    Hero* find(const std::string& hero_id);
    const Hero* find(const std::string& hero_id) const;
    bool has(const std::string& hero_id) const;
    std::size_t count() const;
    std::vector<Hero> all() const;
    std::vector<Hero> snapshot() const;
    void restore(const std::vector<Hero>& state);
};

struct Journal {
    std::deque<std::pair<std::string, std::vector<Hero>>> frames;

    void record(const std::string& op, const std::vector<Hero>& state);
    std::size_t depth() const;
    bool rewind(std::size_t steps, std::vector<Hero>& state);
};

struct Stats {
    i64 count = 0;
    i64 avg = 0;
    i64 median = 0;
    i64 max_score = 0;
};

constexpr int kGrid = 10;
constexpr std::size_t kJournalCapacity = 512;

Hero* reg_lookup(Registry& registry, const std::string& hero_id);
const Hero* reg_lookup(const Registry& registry, const std::string& hero_id);
bool reg_contains(const Registry& registry, const std::string& hero_id);
Status reg_insert(Registry& registry, const Hero& hero);
std::size_t reg_count(const Registry& registry);
std::vector<Hero> reg_snapshot(const Registry& registry);
void reg_restore(Registry& registry, const std::vector<Hero>& state);
std::vector<std::string> reg_ids(const Registry& registry);
i64 reg_total_kills(const Registry& registry);

void jrn_record(Journal& journal, const std::string& op, const std::vector<Hero>& state);
std::size_t jrn_depth(const Journal& journal);
std::vector<std::string> jrn_labels(const Journal& journal);
bool jrn_rewind(Journal& journal, std::size_t steps, std::vector<Hero>& state);
bool jrn_peek(const Journal& journal, const std::string& op, std::vector<Hero>& state);
void jrn_clear(Journal& journal);

Status lex_tokenize(const std::string& line, Command& command);
const std::string* lex_find(const Command& command, const std::string& key);
Status lex_require(const Command& command, std::initializer_list<const char*> keys);
Status lex_reject_extra(const Command& command, std::initializer_list<const char*> keys);
Status lex_parse_uint(const std::string& raw, i64 low, i64 high, i64& value);
Status lex_parse_id(const std::string& raw, std::string& value);
bool lex_known_verb(const std::string& verb);

Hero dom_make_hero(const std::string& hero_id, i64 hp, i64 power, i64 armor, i64 cell);
bool dom_kind_of(const std::string& name, ThreatKind& kind);
const char* dom_status_name(bool fallen);
const char* dom_status_code(Status status);

Status ops_register(Registry& registry, Journal& journal, const Command& command, std::string& line);
Status ops_move(Registry& registry, Journal& journal, const Command& command, std::string& line);
Status ops_engage(Registry& registry, Journal& journal, const Command& command, std::string& line);
Status ops_upgrade(Registry& registry, Journal& journal, const Command& command, std::string& line);

bool srch_matches(const Hero& hero, const std::string& kind, i64 min_score);
std::vector<Hero> srch_order(const std::vector<Hero>& heroes);
std::vector<Hero> srch_filter(const std::vector<Hero>& heroes, const std::string& kind, i64 min_score);
std::vector<Hero> srch_top_k(const std::vector<Hero>& heroes, std::size_t limit);

Stats met_summarize(const std::vector<Hero>& heroes);
std::string met_summary_line(const Stats& stats);
std::string met_hero_line(const Hero& hero);
std::string met_rank_line(std::size_t index, const Hero& hero);

}  // namespace engine

#endif
