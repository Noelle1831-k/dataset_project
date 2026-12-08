#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using Options = std::unordered_map<std::string, std::string>;

class CommandError : public std::exception {
    std::string code_;
public:
    explicit CommandError(std::string code) : code_(std::move(code)) {}
    const std::string &code() const noexcept { return code_; }
    const char *what() const noexcept override { return code_.c_str(); }
};

struct Rival {
    std::string id;
    std::string car;
    i64 power = 0;
    i64 control = 0;
    i64 runs = 0;
    i64 total = 0;
    i64 best = 0;
    i64 last = 0;
};

using Snapshot = std::unordered_map<std::string, Rival>;

struct ParsedLine {
    std::string command;
    Options options;
};

struct RunArgs {
    std::string id;
    i64 points = 0;
    i64 combo = 0;
    bool clean = false;
};

struct UpdateArgs {
    std::string id;
    std::string field;
    i64 value = 0;
};

ParsedLine parse_line(const std::string &line);
i64 parse_integer(const std::string &raw, i64 low, i64 high);
bool parse_flag(const std::string &raw);
std::string parse_identifier(const std::string &raw);
void require_exact(const Options &options, const std::vector<std::string> &keys);

bool is_car(const std::string &car);
Rival make_rival(const Options &options);
RunArgs parse_run(const Options &options);
UpdateArgs parse_update(const Options &options);
i64 score_run(i64 points, i64 combo, i64 control, bool clean);
i64 note_run(Rival &rival, i64 points, i64 combo, bool clean);

class Registry {
    Snapshot rivals_;
public:
    void add(const Rival &rival);
    Rival &find(const std::string &id);
    void remove(const std::string &id);
    Snapshot snapshot() const;
    void restore(const Snapshot &image);
    std::size_t size() const;
    i64 run_total() const;
    i64 score_total() const;
    const Snapshot &all() const;
};

struct JournalEntry {
    Snapshot before;
    std::string action;
};

class Journal {
    std::vector<JournalEntry> entries_;
    void discard_tail(std::size_t keep);
public:
    void record(const Snapshot &before, const std::string &action);
    bool has_history() const;
    std::size_t size() const;
    std::optional<Snapshot> rewind(i64 steps);
};

class Engine {
public:
    Registry registry;
    Journal journal;
    std::string add_rival(const Options &options);
    std::string record_run(const Options &options);
    std::string update_rival(const Options &options);
    std::string remove_rival(const Options &options);
    std::string rollback(const Options &options);
};

struct RankedRows {
    std::vector<Rival> rows;
    std::size_t eligible = 0;
};

RankedRows rank_rivals(const Snapshot &rivals, i64 top,
                       const std::optional<std::string> &car, i64 minimum);

struct MetricsSummary {
    i64 rivals = 0;
    i64 scored = 0;
    i64 runs = 0;
    i64 total = 0;
    i64 best = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 outliers = 0;
};

i64 mean_value(const std::vector<i64> &values);
i64 median_value(const std::vector<i64> &values);
i64 percentile_value(const std::vector<i64> &values, i64 percent);
MetricsSummary evaluate_metrics(const Registry &registry);
std::string render_stats(const MetricsSummary &summary);
std::vector<std::string> render_board(const std::vector<Rival> &rows, std::size_t eligible);

} // namespace engine
