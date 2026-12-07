#pragma once

#include <algorithm>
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
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

inline constexpr i64 MAX_VALUE = 1000000000LL;
inline constexpr i64 MIN_VALUE = -1000000000LL;
inline constexpr i64 MAX_STEPS = 10000LL;
inline constexpr size_t MAX_ROWS = 1000;
inline constexpr size_t MAX_DATASETS = 128;
inline constexpr i64 ALERT_MAGNITUDE = 500000000LL;

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, i64 &value);
bool digits_only(const std::string &text);
bool valid_id(const std::string &text, size_t limit = 16);
bool valid_name(const std::string &text);
i64 trunc_div(i64 numerator, i64 denominator);
std::string render_err(const std::string &code);

struct Observation {
    std::string key;
    i64 value;
    std::string tag;
};

struct Dataset {
    std::string dataset_id;
    std::string name;
    std::unordered_map<std::string, Observation> rows;
    Observation *get(const std::string &key);
    bool put(const Observation &observation);
    bool discard(const std::string &key, Observation &removed);
    size_t count() const;
};

Dataset build_dataset(const std::string &dataset_id, const std::string &name);
Observation build_observation(const std::string &key, i64 value, const std::string &tag);
bool is_filter_op(const std::string &op);
bool alert_for(i64 value);

class Repository {
public:
    std::unordered_map<std::string, Dataset> datasets;
    i64 created_total = 0;
    i64 removed_total = 0;
    bool create(const std::string &dataset_id, const std::string &name);
    Dataset *get(const std::string &dataset_id);
    bool remove(const std::string &dataset_id);
    size_t dataset_count() const;
    i64 observation_count() const;
};

struct JournalEntry {
    std::string kind;
    std::string dataset_id;
    std::string key;
    std::string tag;
    i64 value = 0;
    i64 old_value = 0;
    std::string old_tag;
};

class JournalLog {
public:
    void record_register(const std::string &dataset_id);
    void record_append(const std::string &dataset_id, const std::string &key);
    void record_update(const std::string &dataset_id, const std::string &key,
                       i64 old_value, const std::string &old_tag);
    void record_remove(const std::string &dataset_id, const std::string &key,
                       i64 value, const std::string &tag);
    size_t size() const;
    JournalEntry pop_last();
    bool apply_undo(const JournalEntry &entry, Repository &repo);

private:
    std::deque<JournalEntry> entries_;
    i64 recorded_total_ = 0;
    i64 replayed_total_ = 0;
};

class OperationEngine {
public:
    OperationEngine(Repository &repo, JournalLog &journal);
    std::vector<std::string> register_command(const std::vector<std::string> &args);
    std::vector<std::string> append_command(const std::vector<std::string> &args);
    std::vector<std::string> update_command(const std::vector<std::string> &args);
    std::vector<std::string> remove_command(const std::vector<std::string> &args);
    std::vector<std::string> rollback_command(const std::vector<std::string> &args);

private:
    Repository &repo_;
    JournalLog &journal_;
    std::string validate_observation(const std::string &dataset_id, const std::string &key,
                                     const std::string &raw_value, const std::string &tag);
};

bool compare_value(i64 value, const std::string &op, i64 threshold);
bool observation_less(const Observation &left, const Observation &right);
std::vector<Observation> filter_observations(Dataset &dataset, const std::string &op,
                                             i64 threshold, const std::string *tag);
std::vector<Observation> top_values(Dataset &dataset, size_t limit);

struct Stats {
    size_t rows = 0;
    i64 sum = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p25 = 0;
    i64 p75 = 0;
    i64 min_value = 0;
    i64 max_value = 0;
    i64 outliers = 0;
};

i64 median_sorted(const std::vector<i64> &values);
i64 percentile_sorted(const std::vector<i64> &values, i64 percent);
Stats summarize(const Dataset &dataset);
std::string format_report(const std::string &dataset_id, const Stats &stats);
std::vector<std::string> format_filter(const std::vector<Observation> &matches);
i64 compute_spread(const Stats &stats);

struct RouteResult {
    std::vector<std::string> lines;
    bool stop = false;
};

class CommandRouter {
public:
    CommandRouter();
    RouteResult dispatch(const std::string &cmd, const std::vector<std::string> &args);
    std::vector<std::string> handle_filter(const std::vector<std::string> &args);
    std::vector<std::string> handle_report(const std::vector<std::string> &args);

private:
    Repository repo_;
    JournalLog journal_;
    OperationEngine engine_;
    std::map<std::string, int> routes_;
};
} // namespace engine
