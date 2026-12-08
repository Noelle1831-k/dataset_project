#ifndef BATTLE_SQUAD_COMMON_HPP
#define BATTLE_SQUAD_COMMON_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <initializer_list>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

constexpr std::size_t MAX_UNITS = 512;
constexpr std::size_t MAX_FRAMES = 96;

enum class Status { Ok, Syntax, Unknown, Missing, Value, Duplicate, NotFound, Empty, Full, History };
enum class Role { Vanguard, Ranger, Medic };

struct ProtocolError : public std::exception {
    Status status;
    explicit ProtocolError(Status code) : status(code) {}
    const char* what() const noexcept override { return "protocol error"; }
};

struct Fields {
    std::map<std::string, std::string> values;
    bool has(const std::string& key) const;
};

struct Unit {
    std::string id;
    std::string name;
    Role role = Role::Vanguard;
    i64 power = 0;
    i64 stamina = 0;
    i64 cost = 0;
    int active = 1;
};

struct Battle {
    i64 wins = 0;
    i64 losses = 0;
    i64 total_score = 0;
    i64 best_score = 0;
    i64 last_wave = 0;
};

struct RosterQuery {
    std::optional<Role> role;
    std::optional<int> active;
    i64 min_power = 0;
    i64 max_power = 999;
    std::string sort = "id";
    std::string order = "asc";
    int limit = 100;
};

std::string status_tag(Status status);
[[noreturn]] void lex_fail(Status status);
std::vector<std::string> lex_tokenize(const std::string& line);
Fields lex_split_fields(const std::vector<std::string>& tokens, std::size_t start);
void lex_require_keys(const Fields& fields, std::initializer_list<const char*> allowed);
i64 lex_int(const Fields& fields, const std::string& key, i64 low, i64 high);
std::optional<i64> lex_optional_int(const Fields& fields, const std::string& key, i64 low, i64 high);
std::string lex_text(const Fields& fields, const std::string& key, std::size_t limit);
std::string lex_id(const Fields& fields);
Role lex_role(const Fields& fields);
std::string lex_upper(std::string text);

Role dom_role_from_text(const std::string& text);
std::string dom_role_name(Role role);
Unit dom_build(const std::string& id, const std::string& name, Role role,
               i64 power, i64 stamina, i64 cost);
i64 dom_adjusted_power(const Unit& unit);
Unit dom_with_stats(const Unit& unit, std::optional<i64> power,
                   std::optional<i64> stamina, std::optional<i64> cost);
std::string dom_unit_line(const Unit& unit);

class Registry {
public:
    std::vector<Unit> units;
    std::size_t index_of(const std::string& id) const;
    const Unit* find(const std::string& id) const;
    Unit* find_mut(const std::string& id);
    bool add(const Unit& unit);
    bool remove(const std::string& id, Unit& removed);
    Unit* update(const std::string& id, std::optional<i64> power,
                 std::optional<i64> stamina, std::optional<i64> cost);
    std::size_t count() const;
    std::size_t active_count() const;
    i64 total_power() const;
};

class JournalLog {
public:
    struct Frame {
        std::vector<Unit> units;
        Battle battle;
    };

    std::vector<Frame> frames;
    JournalLog(const std::vector<Unit>& units, const Battle& battle);
    void commit(const std::vector<Unit>& units, const Battle& battle);
    bool rollback(int steps, std::vector<Unit>& restored_units, Battle& restored_battle);
    std::size_t depth() const;
};

class OperationEngine {
public:
    Registry registry;
    Battle battle;
    JournalLog journal;
    i64 tick = 0;

    OperationEngine();
    std::vector<std::string> recruit(const Fields& fields);
    std::vector<std::string> update(const Fields& fields);
    std::vector<std::string> remove(const Fields& fields);
    std::vector<std::string> drill(const Fields& fields);
    std::vector<std::string> rollback(const Fields& fields);
};

std::size_t reg_size(const Registry& registry);
int jrn_reachable(const JournalLog& journal);
std::string ops_result_label(bool won);
std::vector<std::string> ops_run(OperationEngine& engine, const std::string& command,
                                 const Fields& fields);

RosterQuery srch_parse_query(const Fields& fields);
std::vector<std::string> srch_run_roster(const std::vector<Unit>& units, const Fields& fields);

i64 met_integer_mean(const std::vector<i64>& values);
i64 met_median(const std::vector<i64>& values);
i64 met_percentile(const std::vector<i64>& values, int percent);
std::size_t met_count_outliers(const std::vector<i64>& values);
i64 met_winrate_bp(i64 wins, i64 losses);
std::string met_format_unit(const Unit& unit);
std::vector<std::string> met_render_stats(const std::vector<Unit>& units, const Battle& battle);

std::vector<std::string> dispatch(OperationEngine& engine, const std::string& command,
                                  const Fields& fields);
int run_cli();

}  // namespace engine

#endif
