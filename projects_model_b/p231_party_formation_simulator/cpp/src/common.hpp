#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <list>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using ArgMap = std::map<std::string, std::string>;
using HeroMap = std::unordered_map<std::string, struct Hero>;
using PartyMap = std::unordered_map<std::string, struct Party>;

enum class Status {
    Ok = 0,
    Syntax,
    BadArg,
    Bounds,
    BadRole,
    Duplicate,
    NotFound,
    PartySize,
    MemberDup,
    Unknown
};

inline bool is_ok(Status status) {
    return status == Status::Ok;
}

inline Status fail(Status status, std::string &error, const char *code) {
    error = code;
    return status;
}

struct Hero {
    std::string id;
    std::string role;
    i64 power = 0;
    i64 synergy = 0;
    i64 registered_step = 0;
};

struct Party {
    std::string id;
    std::vector<std::string> members;
    i64 formed_step = 0;
};

class Registry {
public:
    Status add(const Hero &hero, std::string &error);
    const Hero *find(const std::string &hero_id) const;
    Hero *find_mutable(const std::string &hero_id);
    bool contains(const std::string &hero_id) const;
    Status update(const std::string &hero_id, bool set_power, i64 power,
                  bool set_synergy, i64 synergy, Hero &updated,
                  std::string &error);
    Status remove(const std::string &hero_id, Hero &removed,
                  std::string &error);
    std::size_t size() const;
    HeroMap snapshot() const;
    void replace(const HeroMap &state);
    const HeroMap &heroes() const;

private:
    HeroMap heroes_;
};

class Journal {
public:
    void record(const Registry &registry, const PartyMap &parties,
                const std::string &label);
    bool restore(i64 step, Registry &registry, PartyMap &parties);
    i64 current_step() const;
    std::size_t size() const;

private:
    struct Entry {
        i64 step = 0;
        std::string label;
        HeroMap heroes;
        PartyMap parties;
    };
    std::vector<Entry> entries_;
};

struct ScoreParts {
    i64 score = 0;
    i64 avg_power = 0;
    i64 avg_synergy = 0;
    i64 coverage = 0;
    i64 median = 0;
};

struct RankRow {
    i64 rank = 0;
    std::string party_id;
    i64 score = 0;
    i64 formed_step = 0;
};

Status lex_require_id(const std::string &raw, std::string &value,
                     std::string &error);
Status lex_decode_int(const std::string &raw, i64 low, i64 high, i64 &value,
                      std::string &error);
Status lex_decode_list(const std::string &raw, std::size_t low_count,
                       std::size_t high_count, std::vector<std::string> &values,
                       std::string &error);
Status lex_parse_line(const std::string &line, std::string &command,
                      ArgMap &args, std::string &error);

Status dom_make_hero(const std::string &hero_id, const std::string &role,
                     i64 power, i64 synergy, i64 step, Hero &hero,
                     std::string &error);
Status dom_make_party(const std::string &party_id,
                      const std::vector<std::string> &members, i64 step,
                      Party &party, std::string &error);
i64 dom_clamp_score(i64 value);

Status reg_add(Registry &registry, const Hero &hero, std::string &error);
const Hero *reg_find(const Registry &registry, const std::string &hero_id);
bool reg_has(const Registry &registry, const std::string &hero_id);

Status met_score_components(const std::vector<Hero> &heroes,
                            ScoreParts &parts);
std::string met_format_eval(const std::string &party_id, std::size_t size,
                            const ScoreParts &parts);
std::vector<std::string> met_render_rank(const std::vector<RankRow> &rows);

Status srch_rank(const PartyMap &parties, const Registry &registry,
                 i64 limit, std::vector<RankRow> &rows);

Status ops_check_keys(const ArgMap &args,
                      std::initializer_list<const char *> allowed,
                      std::initializer_list<const char *> required,
                      std::string &error);

class Engine {
public:
    Engine();
    Status apply(const std::string &command, const ArgMap &args,
                 std::vector<std::string> &output, std::string &error);
    const Registry &registry() const;
    const PartyMap &parties() const;

private:
    Status register_hero(const ArgMap &args, std::vector<std::string> &output,
                         std::string &error);
    Status form_party(const ArgMap &args, std::vector<std::string> &output,
                      std::string &error);
    Status update_hero(const ArgMap &args, std::vector<std::string> &output,
                       std::string &error);
    Status remove_hero(const ArgMap &args, std::vector<std::string> &output,
                       std::string &error);
    Status evaluate(const ArgMap &args, std::vector<std::string> &output,
                    std::string &error);
    Status rollback(const ArgMap &args, std::vector<std::string> &output,
                    std::string &error);
    void commit(const std::string &label);

    Registry registry_;
    PartyMap parties_;
    Journal journal_;
};

}  // namespace engine

#endif
