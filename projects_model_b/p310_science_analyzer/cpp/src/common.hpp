#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <exception>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 VALUE_MIN = -1000000;
constexpr i64 VALUE_MAX = 1000000;
constexpr i64 WEIGHT_MIN = 1;
constexpr i64 WEIGHT_MAX = 100;

enum class Status {
    Ok,
    BadArg,
    NotFound,
    Empty,
    Duplicate,
    Rollback,
    Syntax
};

struct EngineError {
    Status status;
    explicit EngineError(Status value) : status(value) {}
};

[[noreturn]] void fail(Status status);
std::string status_code(Status status);

struct Sample {
    std::string id;
    std::string group;
    i64 value = 0;
    i64 weight = 1;
    i64 score() const { return value * weight; }
};

Sample dom_make_sample(const std::string &id, const std::string &group, i64 value, i64 weight);
Sample dom_changed_sample(const Sample &source, i64 value, i64 weight);
bool dom_valid_sample(const Sample &sample);
i64 dom_metric_value(const Sample &sample, const std::string &metric);

struct ParseResult {
    bool blank = false;
    std::string command;
    std::map<std::string, std::string> pairs;
};

ParseResult lex_parse_line(const std::string &line);
i64 lex_parse_int(const std::string &raw, i64 low, i64 high);
std::string lex_parse_identifier(const std::string &raw, std::size_t maximum);
std::string lex_choice(const std::map<std::string, std::string> &pairs,
                       const std::string &key,
                       const std::vector<std::string> &choices,
                       const std::string &fallback);
void lex_ensure_keys(const std::map<std::string, std::string> &pairs,
                     const std::vector<std::string> &required,
                     const std::vector<std::string> &optional = {});

struct Counters {
    std::size_t count = 0;
    i64 total_value = 0;
    i64 total_weight = 0;
};

class Registry {
public:
    std::size_t size() const;
    bool contains(const std::string &id) const;
    std::optional<Sample> get(const std::string &id) const;
    bool add(const Sample &sample);
    bool replace(const Sample &sample);
    bool remove(const std::string &id);
    std::vector<Sample> all_samples() const;
    Counters counters() const;

private:
    std::unordered_map<std::string, Sample> items_;
};

class JournalLog {
public:
    enum class Kind { Register, Update, Remove };

    struct Entry {
        Kind kind;
        Sample current;
        Sample previous;
    };

    std::size_t length() const;
    void record_register(const Sample &sample);
    void record_update(const Sample &previous, const Sample &current);
    void record_remove(const Sample &sample);
    const Entry *peek() const;
    std::size_t replay_undo(std::size_t count, Registry &registry);

private:
    std::deque<Entry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    std::string register_sample(const std::map<std::string, std::string> &pairs);
    std::string update_sample(const std::map<std::string, std::string> &pairs);
    std::string remove_sample(const std::map<std::string, std::string> &pairs);
    std::string rollback(const std::map<std::string, std::string> &pairs);

private:
    Registry &registry_;
    JournalLog &journal_;
};

struct GroupSelection {
    std::string label;
    std::vector<Sample> items;
};

GroupSelection srch_select_group(const Registry &registry,
                                 const std::map<std::string, std::string> &pairs);
std::vector<Sample> srch_filter(const Registry &registry,
                                const std::map<std::string, std::string> &pairs);
struct RankResult {
    std::string metric;
    std::vector<Sample> items;
};
RankResult srch_leaderboard(const Registry &registry,
                            const std::map<std::string, std::string> &pairs);

struct Stats {
    std::size_t n = 0;
    i64 sum = 0;
    i64 minimum = 0;
    i64 maximum = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p25 = 0;
    i64 p75 = 0;
    i64 iqr = 0;
    std::size_t outliers = 0;
};

i64 met_trunc_div(i64 total, i64 count);
Stats met_compute_stats(const std::vector<Sample> &items);
std::string met_render_report(const std::vector<Sample> &items, const std::string &group);
std::string met_render_filter(const std::vector<Sample> &items);
std::string met_render_leaderboard(const std::vector<Sample> &items);

}  // namespace engine
