#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 kScoreBase = 10000;
constexpr i64 kLoadDivisor = 4;
constexpr i64 kDelayFactor = 4;
constexpr i64 kDelayPenaltyCap = 4000;
constexpr i64 kDelayAlertSec = 300;
constexpr i64 kMinStopIndex = 0;
constexpr i64 kMaxStopIndex = 999;
constexpr i64 kMinDelaySec = -600;
constexpr i64 kMaxDelaySec = 3600;
constexpr i64 kCapMin = 1;
constexpr i64 kCapMax = 200;
constexpr i64 kMaxRollback = 1000000;
constexpr std::size_t kMaxTokens = 16;
constexpr i64 kRankMin = 1;
constexpr i64 kRankMax = 200;

class ProtocolError {
  public:
    explicit ProtocolError(std::string code) : code_(std::move(code)) {}
    const std::string &code() const { return code_; }

  private:
    std::string code_;
};

struct Vehicle {
    std::string vid;
    std::string mode;
    std::string route;
    i64 capacity = 0;
    i64 stop_index = 0;
    i64 delay_sec = 0;
    i64 passengers = 0;
};

struct Registry {
    std::unordered_map<std::string, Vehicle> items;
    std::map<std::string, i64> mode_counts;

    std::size_t size() const { return items.size(); }
};

struct JournalEntry {
    std::string vid;
    bool had_before = false;
    Vehicle before;
};

struct Journal {
    std::deque<JournalEntry> entries;
};

struct FilterClause {
    std::string mode;
    std::string status;
    std::string route;
    bool has_min = false;
    bool has_max = false;
    i64 min_score = 0;
    i64 max_score = 0;
};

// lexer.cpp
std::vector<std::string> split_words(const std::string &line);
i64 parse_int(const std::string &token, i64 lo, i64 hi);
std::string parse_word(const std::string &token, std::size_t lo_len, std::size_t hi_len);
std::map<std::string, std::string> parse_pairs(const std::vector<std::string> &tokens,
                                              const std::vector<std::string> &allowed,
                                              std::size_t min_count, std::size_t max_count);

// domain.cpp
const std::vector<std::string> &modes();
const std::vector<std::string> &statuses();
bool valid_mode(const std::string &mode);
bool valid_status(const std::string &status);
Vehicle make_vehicle(const std::string &vid, const std::string &mode,
                     const std::string &route, i64 capacity);
std::string status_of(const Vehicle &vehicle);
i64 load_penalty(const Vehicle &vehicle);
i64 delay_penalty(const Vehicle &vehicle);
i64 score_of(const Vehicle &vehicle);
bool passengers_fit(const Vehicle &vehicle, i64 passengers);

// registry.cpp
bool registry_add(Registry &reg, const Vehicle &vehicle);
bool registry_replace(Registry &reg, const Vehicle &vehicle);
bool registry_drop(Registry &reg, const std::string &vid);
Vehicle *registry_find(Registry &reg, const std::string &vid);
const Vehicle *registry_find(const Registry &reg, const std::string &vid);
bool registry_has(const Registry &reg, const std::string &vid);
std::vector<std::string> registry_ids(const Registry &reg);
i64 registry_mode_count(const Registry &reg, const std::string &mode);
i64 registry_total_passengers(const Registry &reg);

// journal.cpp
void journal_record(Journal &log, const std::string &vid, const Vehicle *before);
i64 journal_remaining(const Journal &log);
i64 journal_replay(Journal &log, Registry &reg, i64 limit);

// ops.cpp
std::vector<std::string> op_register(Registry &reg, Journal &log,
                                     const std::vector<std::string> &args);
std::vector<std::string> op_update(Registry &reg, Journal &log,
                                   const std::vector<std::string> &args);
std::vector<std::string> op_remove(Registry &reg, Journal &log,
                                   const std::vector<std::string> &args);
std::vector<std::string> op_rollback(Registry &reg, Journal &log,
                                     const std::vector<std::string> &args);

// search.cpp
FilterClause parse_filter(const std::vector<std::string> &tokens);
bool filter_matches(const Vehicle &vehicle, const FilterClause &clause);
std::vector<std::string> render_filter(const Registry &reg,
                                       const std::vector<std::string> &tokens);
std::vector<std::string> render_leaderboard(const Registry &reg,
                                            const std::vector<std::string> &tokens);

// metrics.cpp
i64 trunc_div(i64 total, i64 count);
i64 average(const std::vector<i64> &values);
i64 median_x2(const std::vector<i64> &values);
i64 percentile_90(const std::vector<i64> &values);
i64 count_outliers(const std::vector<i64> &values);
std::vector<std::string> render_report(const Registry &reg);

// main.cpp
int run(std::istream &in, std::ostream &out);

}  // namespace engine
