#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cctype>
#include <initializer_list>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Args = std::map<std::string, std::string>;

struct CliError {
    explicit CliError(std::string c) : code(std::move(c)) {}
    std::string code;
};

struct Token {
    std::string verb;
    std::vector<std::string> raw;
};

Token tokenize(const std::string &line);
bool valid_id(const std::string &value);
bool valid_target(const std::string &value);
i64 decode_int(const std::string &value);
i64 decode_bounded(const std::string &value, i64 low, i64 high);
Args split_args(const std::vector<std::string> &raw);
void check_keys(const Args &args, std::initializer_list<const char *> allowed);
bool has_key(const Args &args, const std::string &key);
std::string require_arg(const Args &args, const std::string &key);

const i64 SIZE_MAX_MB = 1000000;
const i64 RATIO_MAX_BP = 10000;
const i64 BUDGET_MAX = 999999999;
const i64 TOPK_MAX = 100000000;

struct Archive {
    std::string ident;
    std::string target;
    std::string mode;
    i64 size = 0;
    i64 ratio = 0;
};

std::string normalize_mode(const std::string &value);
i64 default_ratio(const std::string &mode);
Archive build_archive(const std::string &ident, const std::string &target,
                      const std::string &mode, i64 size, bool has_ratio,
                      i64 ratio);
i64 effective_mb(const Archive &archive);
i64 restore_cost(const Archive &archive);
std::string restore_status(i64 cost, bool has_budget, i64 budget, i64 &remaining);

struct Registry {
    std::unordered_map<std::string, Archive> items;
    bool has(const std::string &ident) const;
    const Archive *find(const std::string &ident) const;
    void add(const Archive &archive);
    bool remove(const std::string &ident);
    std::size_t count() const;
    std::vector<std::string> ids() const;
    std::vector<Archive> all_items() const;
    i64 total_size() const;
    i64 total_units() const;
    std::map<std::string, Archive> snapshot() const;
    void load(const std::map<std::string, Archive> &state);
};

struct JournalEntry {
    std::string op;
    std::map<std::string, Archive> state;
};

struct Journal {
    std::vector<JournalEntry> entries;
    void push(const std::string &op, std::map<std::string, Archive> state);
    std::size_t depth() const;
    const JournalEntry *peek(std::size_t back) const;
    i64 rollback(Registry &registry, i64 steps);
};

struct OperationEngine {
    Registry *registry;
    Journal *journal;
    std::string handle_register(const Args &args);
    std::string handle_update(const Args &args);
    std::string handle_remove(const Args &args);
    std::string handle_restore(const Args &args);
    std::string handle_rollback(const Args &args);
};

struct FilterCriteria {
    std::string mode = "ALL";
    i64 low = 0;
    i64 high = SIZE_MAX_MB;
    bool has_target = false;
    std::string target;
    std::string sort = "id";
    std::string dir = "asc";
    bool has_topk = false;
    i64 topk = 0;
};

FilterCriteria parse_filter(const Args &args);
std::vector<Archive> select_rows(const std::vector<Archive> &items,
                                 const FilterCriteria &criteria);
std::vector<Archive> order_rows(const std::vector<Archive> &rows,
                                const std::string &field,
                                const std::string &dir);

struct MetricsBundle {
    i64 count = 0;
    i64 total = 0;
    i64 units = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 max = 0;
    i64 min = 0;
    i64 outliers = 0;
    i64 full = 0;
    i64 incr = 0;
};

MetricsBundle compute_metrics(const std::vector<Archive> &items);
std::string render_report(const MetricsBundle &bundle);
std::vector<std::string> render_rows(const std::vector<Archive> &rows);

}  // namespace engine

#endif
