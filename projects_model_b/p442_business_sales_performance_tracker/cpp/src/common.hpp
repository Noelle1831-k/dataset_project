#ifndef SALES_COMMON_HPP
#define SALES_COMMON_HPP
#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;
constexpr i64 kAmountMax = 1000000000LL;
constexpr i64 kTargetMax = 1000000000LL;
constexpr std::size_t kIdMax = 16;
constexpr std::size_t kRepMax = 12;
constexpr std::size_t kRegionMax = 8;

struct Tokenized { bool valid = false; std::vector<std::string> parts; };
Tokenized lex_line(const std::string& raw);
bool lex_integer(const std::string& text, i64 low, i64 high, i64& out);
bool lex_ident(const std::string& text, std::size_t limit, std::string& out);
bool lex_status(const std::string& text, std::string& out);
bool lex_options(const std::vector<std::string>& parts, const std::set<std::string>& keys,
                 std::map<std::string, std::string>& out);

struct Sale {
    std::string id;
    std::string rep;
    std::string region;
    i64 amount = 0;
    bool closed = false;
};
bool dom_build(const std::string& id, const std::string& rep, const std::string& region,
               i64 amount, Sale& out);
bool dom_goal_ok(i64 target);
i64 dom_median(std::vector<i64> values);
void dom_close(Sale& sale);

struct Totals { std::size_t total; std::size_t open; std::size_t closed; };
struct State {
    std::map<std::string, Sale> records;
    std::map<std::string, i64> goals;
};
struct Registry {
    std::map<std::string, Sale> records;
    std::map<std::string, i64> goals;
    bool exists(const std::string& id) const;
    Sale* find(const std::string& id);
    const Sale* find(const std::string& id) const;
    void put(const Sale& sale);
    bool erase(const std::string& id);
    bool goal(const std::string& rep, i64& out) const;
    void set_goal(const std::string& rep, i64 target);
    std::vector<Sale> for_rep(const std::string& rep) const;
    std::vector<Sale> all() const;
    State snapshot() const;
    void restore(const State& state);
    Totals totals() const;
};

struct Journal {
    std::vector<State> states;
    void checkpoint(const Registry& registry);
    std::size_t depth() const;
    bool can_rollback(std::size_t steps) const;
    bool rollback(Registry& registry, std::size_t steps, std::size_t& remaining);
};
bool reg_exists(const Registry& registry, const std::string& id);
Sale* reg_mutable(Registry& registry, const std::string& id);
void reg_store(Registry& registry, const Sale& sale);
bool reg_delete(Registry& registry, const std::string& id);
bool reg_target(const Registry& registry, const std::string& rep, i64& target);
void reg_target_set(Registry& registry, const std::string& rep, i64 target);
void jrn_checkpoint(Journal& journal, const Registry& registry);
bool jrn_can_rollback(const Journal& journal, std::size_t steps);
bool jrn_rewind(Registry& registry, Journal& journal, std::size_t steps, std::size_t& remaining);
std::string ops_register(Registry&, Journal&, const std::string&, const std::string&,
                         const std::string&, i64);
std::string ops_update(Registry&, Journal&, const std::string&, i64);
std::string ops_close(Registry&, Journal&, const std::string&);
std::string ops_remove(Registry&, Journal&, const std::string&);
std::string ops_goal(Registry&, Journal&, const std::string&, i64);

struct BoardRow { std::string rep; i64 revenue = 0; std::size_t deals = 0; };
std::vector<Sale> srch_filter(const Registry& registry, const std::string& region,
                              const std::string& status, i64 low, i64 high);
std::vector<BoardRow> srch_leaderboard(const Registry& registry, std::size_t limit);
std::string met_report(const Registry& registry, const std::string& rep);
std::string met_board(const Registry& registry, std::size_t rank, const BoardRow& row);
}  // namespace engine
#endif
