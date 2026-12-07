#ifndef BUDGET_COMMON_HPP
#define BUDGET_COMMON_HPP

#include <algorithm>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;

constexpr i64 kMaxLimit = 1000000000LL;
constexpr i64 kMaxAmount = 1000000000LL;
constexpr i64 kMaxUsage = 1000000LL;
constexpr i64 kUnderCeil = 8000LL;
constexpr i64 kNearCeil = 10000LL;
constexpr i64 kOutlierFloor = 15000LL;

enum class Status { Ok, BadArg, NotFound, Empty, Range, Exists, Syntax };
enum class BudgetState { Under, Near, Over };
enum class JournalKind { Create, Spend, Update, Remove };

struct Budget {
    std::string id;
    std::string category;
    i64 limit = 0;
    i64 spent = 0;
    bool active = true;
};

struct Reply {
    bool ok = false;
    std::vector<std::string> lines;
};

struct Registry {
    std::unordered_map<std::string, Budget> items;
};

struct JournalEntry {
    JournalKind kind = JournalKind::Create;
    std::string id;
    i64 value = 0;
    Budget snapshot;
    bool has_snapshot = false;
};

struct Journal {
    std::vector<JournalEntry> entries;
};

struct Engine {
    Registry repo;
    Journal journal;
};

Reply error_reply(Status code);
std::string status_code(Status code);

std::string lex_upper(const std::string &text);
std::vector<std::string> lex_tokenize(const std::string &line);
bool lex_parse_id(const std::string &text, std::string &output, Status &status);
bool lex_parse_category(const std::string &text, std::string &output, Status &status);
bool lex_parse_uint(const std::string &text, i64 maximum, i64 &output, Status &status);
bool lex_parse_args(const std::vector<std::string> &tokens,
                    std::initializer_list<const char *> allowed,
                    std::map<std::string, std::string> &output, Status &status);
bool lex_require(const std::map<std::string, std::string> &args,
                 std::initializer_list<const char *> keys, Status &status);

i64 dom_usage_bp(const Budget &budget);
BudgetState dom_state_for(i64 bp);
std::string dom_state_name(BudgetState state);
bool dom_parse_state(std::string text, BudgetState &state);
std::string dom_format_row(const Budget &budget);

bool reg_add(Registry &registry, const Budget &budget);
Budget *reg_get(Registry &registry, const std::string &id);
void reg_erase(Registry &registry, const std::string &id);
bool reg_mark_removed(Registry &registry, const std::string &id);
void reg_restore(Registry &registry, const Budget &snapshot);
std::vector<Budget *> reg_active(Registry &registry);
i64 reg_removed_count(Registry &registry);

void jrn_record(Journal &journal, JournalKind kind, const std::string &id,
                i64 value = 0, const Budget *snapshot = nullptr);
std::size_t jrn_remaining(const Journal &journal);
bool jrn_rollback(Registry &registry, Journal &journal, i64 count, Status &status);

Reply ops_create(Engine &engine, const std::vector<std::string> &tokens);
Reply ops_spend(Engine &engine, const std::vector<std::string> &tokens);
Reply ops_update(Engine &engine, const std::vector<std::string> &tokens);
Reply ops_remove(Engine &engine, const std::vector<std::string> &tokens);
Reply ops_rollback(Engine &engine, const std::vector<std::string> &tokens);

Reply srch_filter(Registry &registry, const std::vector<std::string> &tokens);
std::vector<std::string> met_report(Registry &registry);

}  // namespace engine

#endif
