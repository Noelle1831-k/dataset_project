#pragma once
#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <limits.h>
#include <inttypes.h>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, Duplicate, NotFound, Empty, Paused };

struct Learner {
    std::string learner_id;
    std::string name;
    i64 target = 0;
    std::string status = "active";
    i64 sessions = 0;
    i64 minutes = 0;
    i64 vocab = 0;
    i64 grammar = 0;
};

struct Query {
    bool has_status = false;
    std::string status;
    bool has_min = false;
    i64 min_minutes = 0;
    bool has_max = false;
    i64 max_minutes = 0;
    std::string sort_key = "id";
    std::string direction = "asc";
};

struct JournalEntry {
    std::string action;
    std::string learner_id;
    bool present = false;
    Learner before;
};

struct Stats {
    i64 learners = 0;
    i64 active = 0;
    i64 paused = 0;
    i64 minutes = 0;
    i64 sessions = 0;
    i64 vocab = 0;
    i64 grammar = 0;
    i64 mean_minutes = 0;
    i64 median_minutes = 0;
    i64 p90_minutes = 0;
};

std::vector<std::string> split_line(const std::string &line);
bool is_id(const std::string &value);
bool is_name(const std::string &value);
bool to_int(const std::string &value, i64 low, i64 high, i64 &out);
bool decode_options(const std::vector<std::string> &tokens,
                    std::map<std::string, std::string> &options);
bool build_query(const std::map<std::string, std::string> &options, Query &query);

i64 progress_bps(const Learner &learner);
i64 mastery_bps(const Learner &learner);
bool valid_status(const std::string &value);
std::string alert_for(const Learner &learner);
std::string crossing_alert(const Learner &before, const Learner &after);

class Registry {
public:
    bool add(const Learner &learner);
    Learner *get(const std::string &learner_id);
    const Learner *get(const std::string &learner_id) const;
    bool contains(const std::string &learner_id) const;
    bool remove(const std::string &learner_id);
    void replace(const Learner &learner);
    std::vector<const Learner *> values() const;
    std::size_t size() const;
private:
    std::map<std::string, Learner> rows_;
};

class Journal {
public:
    void record(const std::string &action, const std::string &learner_id,
                const Learner *before);
    i64 replay(Registry &registry, i64 steps);
private:
    std::deque<JournalEntry> entries_;
};

std::vector<std::string> register_learner(Registry &registry, Journal &journal,
                                          const std::string &learner_id,
                                          const std::string &name, i64 target);
std::vector<std::string> log_session(Registry &registry, Journal &journal,
                                     const std::string &learner_id, i64 minutes,
                                     i64 vocab, i64 grammar);
std::vector<std::string> update_learner(Registry &registry, Journal &journal,
                                        const std::string &learner_id,
                                        const std::string &field,
                                        const std::string &value);
std::vector<std::string> remove_learner(Registry &registry, Journal &journal,
                                        const std::string &learner_id);

bool matches(const Learner &learner, const Query &query);
i64 sort_value(const Learner &learner, const std::string &key);
std::vector<const Learner *> sort_rows(std::vector<const Learner *> rows,
                                       const std::string &key,
                                       const std::string &direction);
std::vector<const Learner *> select_rows(const std::vector<const Learner *> &rows,
                                         const Query &query);
i64 metric_value(const Learner &learner, const std::string &metric);
std::vector<const Learner *> leaderboard(const std::vector<const Learner *> &rows,
                                         const std::string &metric, i64 limit);

i64 percentile90(std::vector<i64> values);
Stats calculate(const std::vector<const Learner *> &rows);
std::string render_detail(const std::string &prefix, const Learner &learner);
std::string render_summary(const Stats &stats);
std::string render_rank(i64 position, const Learner &learner,
                        const std::string &metric, i64 value);
}
