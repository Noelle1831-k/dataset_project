#pragma once

#include <cstdint>
#include <iostream>
#include <map>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

struct ProtocolError {
    std::string code;
    explicit ProtocolError(const std::string &value) : code(value) {}
};

struct Request {
    std::string command;
    std::map<std::string, std::string> fields;
};

Request lex_tokenize(const std::string &line);
int lex_required_int(const std::map<std::string, std::string> &fields,
                     const std::string &key, int low, int high);
int lex_optional_int(const std::map<std::string, std::string> &fields,
                     const std::string &key, int low, int high, int fallback);
std::string lex_id(const std::map<std::string, std::string> &fields);
void lex_require_keys(const std::map<std::string, std::string> &fields,
                      const std::vector<std::string> &allowed);
std::string lex_mode(const std::map<std::string, std::string> &fields,
                     const std::vector<std::string> &allowed);

enum class ReactionStatus { Ready, Simulated };

struct Reaction {
    std::string ident;
    int atoms = 0;
    int temp = 0;
    int pressure = 0;
    int catalyst = 0;
    int runs = 0;
    i64 last_yield = 0;
    i64 last_energy = 0;
    i64 score = 0;
    ReactionStatus status = ReactionStatus::Ready;
};

struct Metrics {
    i64 yield_bp;
    i64 energy;
    i64 score;
    i64 stability;
    i64 barrier;
};

struct RunResult {
    i64 yield_bp;
    i64 energy;
    i64 score;
};

i64 dom_clamp(i64 low, i64 high, i64 value);
i64 dom_floor_div(i64 numerator, i64 denominator);
Metrics dom_metrics(int atoms, int temp, int pressure, int catalyst,
                    std::optional<i64> override_yield = std::nullopt);
bool dom_field_limits(const std::string &name, int &low, int &high);
Reaction dom_build(const std::string &ident, int atoms, int temp,
                   int pressure, int catalyst);
void dom_rebalance(Reaction &reaction);
RunResult dom_simulate(Reaction &reaction, int cycles);

using Snapshot = std::unordered_map<std::string, Reaction>;

class Registry {
  private:
    std::unordered_map<std::string, Reaction> items_;

  public:
    bool contains(const std::string &ident) const;
    bool add(const Reaction &reaction);
    Reaction *get(const std::string &ident);
    const Reaction *get(const std::string &ident) const;
    bool remove(const std::string &ident);
    std::vector<Reaction> all() const;
    int count() const;
    i64 total_runs() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &state);
};

class Journal {
  private:
    struct Entry {
        i64 revision;
        Snapshot state;
    };
    std::vector<Entry> entries_;

  public:
    i64 revision = 0;
    void record(const Registry &registry);
    int depth() const;
    bool can_rollback(int steps) const;
    Snapshot rollback(int steps, int &popped);
};

class OperationEngine {
  private:
    Registry &registry_;
    Journal &journal_;
    Reaction &lookup(const std::string &ident);

  public:
    OperationEngine(Registry &registry, Journal &journal);
    std::vector<std::string> define(
        const std::map<std::string, std::string> &fields);
    std::vector<std::string> run(
        const std::map<std::string, std::string> &fields);
    std::vector<std::string> update(
        const std::map<std::string, std::string> &fields);
    std::vector<std::string> remove(
        const std::map<std::string, std::string> &fields);
    std::vector<std::string> rollback(
        const std::map<std::string, std::string> &fields);
};

struct Ranked {
    int position;
    Reaction item;
};

std::vector<Reaction> srch_rank_all(std::vector<Reaction> items);
std::vector<Ranked> srch_top_k(const std::vector<Reaction> &items, int k);
std::vector<Reaction> srch_filter_range(const std::vector<Reaction> &items,
                                        i64 low, i64 high);
i64 srch_count_at_least(const std::vector<Reaction> &items, i64 threshold);

i64 met_mean_floor(const std::vector<i64> &values);
i64 met_median_floor(const std::vector<i64> &values);
i64 met_percentile_nearest(const std::vector<i64> &values, int percent);
i64 met_outlier_count(const std::vector<i64> &values);
std::vector<std::string> met_summary_lines(const std::vector<Reaction> &items,
                                           i64 total_runs);
std::vector<std::string> met_stats_lines(const std::vector<Reaction> &items);
std::vector<std::string> met_top_lines(const std::vector<Reaction> &items,
                                       int k);
std::vector<std::string> met_range_lines(const std::vector<Reaction> &items,
                                         i64 low, i64 high);

}  // namespace engine
