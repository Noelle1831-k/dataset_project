#pragma once

#include <cstdint>
#include <cstdio>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <algorithm>

namespace engine {

using i64 = long long;

constexpr i64 DAY_MINUTES = 1440;
constexpr i64 START_MAX = 1439;
constexpr i64 DURATION_MAX = 600;
constexpr i64 PRIORITY_MAX = 5;
constexpr i64 ROLLBACK_MAX = 100000;
constexpr i64 LIMIT_MAX = 100000;

enum class Status { Ok = 0, BadArg, NotFound, Duplicate, Empty };

struct Task {
    i64 task_id = 0;
    std::string name;
    i64 start = 0;
    i64 duration = 0;
    i64 priority = 0;

    i64 finish() const { return start + duration; }
    i64 score() const { return priority * 1000 + duration * 10 - start / 10; }
    bool overlaps(const Task &other) const {
        return start < other.finish() && other.start < finish();
    }
};

struct Metrics {
    i64 count = 0;
    i64 minutes = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 conflicts = 0;
    i64 utilization = 0;
    std::string top = "-";
};

using Snapshot = std::map<i64, Task>;

namespace lexer {
std::vector<std::string> split_line(const std::string &line);
bool parse_int(const std::string &text, i64 &value);
bool valid_id(i64 value);
bool valid_name(const std::string &text);
bool valid_start(i64 value);
bool valid_duration(i64 value);
bool valid_priority(i64 value);
bool valid_window(i64 start, i64 end);
bool valid_steps(i64 value);
bool valid_limit(i64 value);
}

namespace domain {
Task make_task(i64 id, const std::string &name, i64 start, i64 duration, i64 priority);
Task build_update(const Task &previous, i64 start, i64 duration, i64 priority);
std::string priority_label(i64 priority);
}

class Registry {
public:
    i64 count() const;
    const Task *get(i64 task_id) const;
    bool contains(i64 task_id) const;
    Status add(const Task &task);
    bool replace(const Task &task);
    bool remove(i64 task_id);
    std::vector<Task> all() const;
    i64 total_minutes() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &state);
private:
    std::unordered_map<i64, Task> items_;
};

class Journal {
public:
    i64 depth() const;
    void record(const Registry &registry);
    i64 rollback(Registry &registry, i64 steps);
    void clear();
private:
    std::vector<Snapshot> snapshots_;
};

namespace ops {
std::vector<std::string> register_task(Registry &registry, Journal &journal,
                                       const std::vector<std::string> &args);
std::vector<std::string> update_task(Registry &registry, Journal &journal,
                                     const std::vector<std::string> &args);
std::vector<std::string> remove_task(Registry &registry, Journal &journal,
                                     const std::vector<std::string> &args);
std::vector<std::string> rollback(Registry &registry, Journal &journal,
                                  const std::vector<std::string> &args);
}

namespace search {
std::vector<Task> filter_tasks(const std::vector<Task> &tasks, i64 from,
                               i64 to, i64 min_priority);
std::vector<Task> leaderboard(const std::vector<Task> &tasks, i64 limit);
bool best_task(const std::vector<Task> &tasks, Task &result);
std::vector<std::string> render_filter(const std::vector<Task> &tasks);
std::vector<std::string> render_leaderboard(const std::vector<Task> &tasks);
}

namespace metrics {
Metrics compute_metrics(const std::vector<Task> &tasks);
i64 median_duration(const std::vector<i64> &sorted_values);
i64 percentile_nearest_rank(const std::vector<i64> &sorted_values,
                            i64 numerator, i64 denominator);
i64 count_conflicts(const std::vector<Task> &tasks);
std::string render_report(const Registry &registry);
}

}
