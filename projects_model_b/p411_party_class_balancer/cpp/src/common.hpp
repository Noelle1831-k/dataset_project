#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;
using Lines = std::vector<std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

constexpr i64 MAX_POWER = 100;
constexpr i64 MAX_SYNERGY = 100;
constexpr i64 MIN_COST = 1;
constexpr i64 MAX_COST = 999;
constexpr i64 MAX_BUDGET = 4000;

struct CharacterClass {
    std::string id;
    std::string role;
    i64 power = 0;
    i64 synergy = 0;
    i64 cost = 1;
};

struct Registry {
    std::map<std::string, CharacterClass> items;

    const CharacterClass *find(const std::string &id) const;
    bool add(const CharacterClass &entry);
    bool erase(const std::string &id);
    bool replace(const CharacterClass &entry);
    std::vector<CharacterClass> all_items() const;
    std::vector<CharacterClass> snapshot() const;
    void restore(const std::vector<CharacterClass> &state);
    std::size_t count() const;
    std::map<std::string, i64> role_counts() const;
};

struct JournalEntry {
    std::vector<CharacterClass> state;
    std::string label;
};

struct JournalLog {
    std::deque<JournalEntry> entries;

    void record(const Registry &registry, const std::string &label);
    std::size_t depth() const;
    std::size_t rollback(Registry &registry, std::size_t amount);
    std::vector<std::string> labels() const;
};

struct Recommendation {
    bool found = false;
    i64 value = 0;
    i64 cost = 0;
    std::vector<CharacterClass> members;
};

namespace lex {
Lines split_line(const std::string &raw);
bool valid_id(const std::string &token);
bool decode_int(const std::string &token, i64 low, i64 high, i64 &out);
std::string command_of(const Lines &tokens);
bool token_count(const Lines &tokens, std::size_t expected);
std::string lower_word(const std::string &value);
} // namespace lex

namespace dom {
const std::vector<std::string> &role_order();
bool is_role(const std::string &value);
int role_index(const std::string &role);
i64 score_of(const CharacterClass &entry);
CharacterClass build_entry(const std::string &id, const std::string &role,
                           i64 power, i64 synergy, i64 cost);
bool invariants_hold(const CharacterClass &entry);
} // namespace dom

namespace ops {
Lines register_class(Registry &registry, JournalLog &journal, const Lines &tokens);
Lines update_class(Registry &registry, JournalLog &journal, const Lines &tokens);
Lines remove_class(Registry &registry, JournalLog &journal, const Lines &tokens);
Lines rollback(Registry &registry, JournalLog &journal, const Lines &tokens);
} // namespace ops

namespace search {
std::vector<CharacterClass> filter_entries(const Registry &registry,
                                           const std::string &role,
                                           i64 min_power, i64 max_cost);
std::vector<CharacterClass> leaderboard_entries(const Registry &registry, i64 limit);
std::vector<CharacterClass> candidate_pool(const Registry &registry, const std::string &role);
Recommendation recommend_party(const Registry &registry, i64 budget);
} // namespace search

namespace metrics {
i64 basis_points(i64 total, std::size_t count);
Lines render_filter(const std::vector<CharacterClass> &entries);
Lines render_leaderboard(const std::vector<CharacterClass> &entries);
Lines render_recommendation(const Recommendation &result);
std::string render_report(const Registry &registry);
} // namespace metrics

} // namespace engine
