#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Args = std::map<std::string, std::string>;

enum class Status { Ok = 0, Syntax, BadArg, Exists, NotFound, Empty, Policy, Unknown, Internal };
inline const char *status_name(Status status) {
    switch (status) {
    case Status::Syntax: return "SYNTAX";
    case Status::BadArg: return "BAD_ARG";
    case Status::Exists: return "EXISTS";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Empty: return "EMPTY";
    case Status::Policy: return "POLICY";
    case Status::Unknown: return "UNKNOWN";
    case Status::Internal: return "INTERNAL";
    default: return "OK";
    }
}

struct LexFailure { Status status; };
struct EngineFailure { Status status; std::string detail; };
struct Parsed { std::string command; Args args; };

struct Character {
    std::string id;
    std::string name;
    std::string race;
    std::string klass;
    i64 level = 1;
    i64 xp = 0;
    i64 points = 3;
    std::map<std::string, i64> stats;
    std::map<std::string, std::string> equipment;
    i64 score() const;
    Character clone() const;
};

struct Registry {
    std::unordered_map<std::string, Character> chars;
    i64 createdTotal = 0;
    i64 removedTotal = 0;
    bool add(const Character &character);
    const Character *get(const std::string &id) const;
    Character *find(const std::string &id);
    bool remove(const std::string &id);
    std::vector<Character> all() const;
    std::size_t count() const;
    std::unordered_map<std::string, Character> snapshot() const;
    void restore(const std::unordered_map<std::string, Character> &snapshot);
};

struct Journal {
    Registry *registry;
    std::vector<std::unordered_map<std::string, Character>> frames;
    std::size_t limit = 256;
    i64 appliedTotal = 0;
    explicit Journal(Registry *owner);
    std::size_t record(const std::string &label);
    std::size_t available() const;
    bool rollback(i64 steps, std::size_t &remaining);
};

struct Engine {
    Registry *registry;
    Journal *journal;
    std::vector<std::string> create(const Args &args);
    std::vector<std::string> train(const Args &args);
    std::vector<std::string> equip(const Args &args);
    std::vector<std::string> remove(const Args &args);
    std::vector<std::string> rollback(const Args &args);
    std::vector<std::string> inspect(const Args &args);
};

struct Query {
    std::string race;
    std::string klass;
    i64 minLevel = -1;
    i64 maxLevel = -1;
    std::string sort = "SCORE";
    std::string order = "DESC";
    i64 top = -1;
};

extern const char *const STAT_NAMES[4];
extern const char *const SLOT_NAMES[3];
extern const char *const RACE_NAMES[4];
extern const char *const CLASS_NAMES[4];

Parsed lex_tokenize(const std::string &line);
void lex_require(const Args &args, std::initializer_list<const char *> required,
                 std::initializer_list<const char *> optional = {});
i64 lex_int(const std::string &value, i64 low, i64 high);
std::string lex_enum(const std::string &value, std::initializer_list<const char *> choices);
std::string lex_identifier(const std::string &value, std::size_t maxLen = 24);

Character dom_build(const std::string &id, const std::string &name,
                    const std::string &race, const std::string &klass);
i64 dom_apply_experience(Character &character, i64 gain);
bool dom_item(const std::string &item, std::string &slot, std::string &stat, i64 &amount);
bool dom_race(const std::string &token);
bool dom_class(const std::string &token);
bool dom_stat(const std::string &token);
bool dom_slot(const std::string &token);

std::vector<std::string> srch_render_report(const std::vector<Character> &characters,
                                             const Args &args);
i64 met_mean(const std::vector<i64> &values);
i64 met_median(const std::vector<i64> &values);
i64 met_percentile(const std::vector<i64> &values, i64 percent);
i64 met_maximum(const std::vector<i64> &values);
i64 met_minimum(const std::vector<i64> &values);
std::string met_summary(const std::vector<i64> &values);
std::string met_rank(i64 rank, const Character &character);

} // namespace engine

#endif
