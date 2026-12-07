#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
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

enum class Status { Ok, BadArg, Syntax, NotFound, Empty, Duplicate, Unknown };

struct CliError {
    Status code;
    explicit CliError(Status value) : code(value) {}
};

struct Snippet {
    std::string ident;
    std::string lang;
    i64 loc = 0;
    i64 cyclo = 0;
    i64 depth = 0;
    i64 dup = 0;
    i64 seq = 0;
    i64 risk = 0;
    std::string grade;
};

struct ParsedLine {
    std::string command;
    std::unordered_map<std::string, std::string> pairs;
};

struct MetricUpdate {
    bool has_loc = false;
    bool has_cyclo = false;
    bool has_depth = false;
    bool has_dup = false;
    i64 loc = 0;
    i64 cyclo = 0;
    i64 depth = 0;
    i64 dup = 0;
};

struct Registry {
    std::unordered_map<std::string, Snippet> items;
    std::map<std::string, i64> lang_counts;
    i64 sequence = 0;

    i64 next_seq();
    bool contains(const std::string& ident) const;
    Snippet* find(const std::string& ident);
    const Snippet* find(const std::string& ident) const;
    void put(const Snippet& snippet);
    bool remove(const std::string& ident, Snippet* removed = nullptr);
    i64 count() const;
    i64 lang_count(const std::string& lang) const;
    std::vector<Snippet> all() const;
    i64 total_loc() const;
    i64 total_cyclo() const;
};

struct JournalEntry {
    std::string operation;
    std::string ident;
    bool has_before = false;
    Snippet before;
};

struct Journal {
    std::vector<JournalEntry> entries;

    void record(const std::string& operation, const std::string& ident,
                const Snippet* before);
    i64 depth() const;
    bool undo_one(Registry& registry);
    i64 rollback(Registry& registry, i64 steps);
};

struct FilterSpec {
    bool has_lang = false;
    std::string lang;
    bool has_grade = false;
    std::string grade;
    bool has_risk_min = false;
    bool has_risk_max = false;
    bool has_cyclo_min = false;
    bool has_cyclo_max = false;
    bool has_depth_min = false;
    bool has_depth_max = false;
    bool has_dup_min = false;
    bool has_dup_max = false;
    i64 risk_min = 0, risk_max = 0;
    i64 cyclo_min = 0, cyclo_max = 0;
    i64 depth_min = 0, depth_max = 0;
    i64 dup_min = 0, dup_max = 0;
    std::string sort_key = "id";
    std::string order = "asc";
    i64 limit = 0;
};

struct LeaderSpec {
    std::string metric = "risk";
    i64 top = 3;
    std::string order = "desc";
};

ParsedLine lex_parse_line(const std::string& line);
i64 lex_parse_uint(const std::string& value, i64 low, i64 high);
std::string lex_parse_choice(const std::string& value,
                             std::initializer_list<const char*> choices);
void lex_ensure_keys(const std::unordered_map<std::string, std::string>& pairs,
                     std::initializer_list<const char*> allowed,
                     std::initializer_list<const char*> required = {});
MetricUpdate lex_parse_metrics(
    const std::unordered_map<std::string, std::string>& pairs,
    bool need_any = false);

bool dom_valid_id(const std::string& ident);
i64 dom_compute_risk(i64 loc, i64 cyclo, i64 depth, i64 dup);
std::string dom_grade_for(i64 risk);
Snippet dom_build(const std::string& ident, const std::string& lang, i64 loc,
                  i64 cyclo, i64 depth, i64 dup, i64 seq);
Snippet dom_revised(const Snippet& current, const MetricUpdate& changes);

FilterSpec srch_build_filter(const std::unordered_map<std::string, std::string>& pairs);
LeaderSpec srch_build_leader(const std::unordered_map<std::string, std::string>& pairs);
std::vector<Snippet> srch_filter(const std::vector<Snippet>& items,
                                 const FilterSpec& spec);
std::vector<Snippet> srch_rank(const std::vector<Snippet>& items,
                               const LeaderSpec& spec);

std::string met_snippet_line(const Snippet& snippet);
std::vector<std::string> met_filter(const std::vector<Snippet>& items);
std::vector<std::string> met_leaderboard(const std::vector<Snippet>& items,
                                         const LeaderSpec& spec);
std::vector<std::string> met_report(const std::vector<Snippet>& items);
i64 met_median(std::vector<i64> values);
i64 met_p90(std::vector<i64> values);

struct Engine {
    Registry registry;
    Journal journal;

    bool execute(const ParsedLine& line, std::vector<std::string>& output);
};

}  // namespace engine

#endif
