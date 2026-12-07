#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Task {
    std::string id;
    std::string name;
    i64 duration = 0;
    i64 priority = 0;
    i64 deadline = 0;
};

struct Args {
    std::string command;
    std::map<std::string, std::string> values;
};

bool lex_line(const std::string &line, Args &out, std::string &error);
bool parse_nonneg(const std::string &text, i64 low, i64 high, i64 &value);
bool decode_int(const std::map<std::string, std::string> &args,
                const std::string &key, bool required, i64 fallback,
                i64 low, i64 high, i64 &value);
bool only_keys(const std::map<std::string, std::string> &args,
               const std::set<std::string> &allowed);

bool identifier_ok(const std::string &text);
bool name_ok(const std::string &text);
bool make_task(const std::string &id, const std::string &name, i64 duration,
               i64 priority, i64 deadline, Task &out);
std::string render_task(const Task &task);
std::vector<Task> clone_tasks(const std::vector<Task> &tasks);

class Registry {
public:
    bool add(const Task &task);
    bool contains(const std::string &id) const;
    const Task *get(const std::string &id) const;
    bool replace(const Task &task);
    bool remove(const std::string &id);
    std::vector<Task> all() const;
    size_t count() const;
    std::vector<Task> snapshot() const;
    size_t restore(const std::vector<Task> &snapshot);
private:
    std::unordered_map<std::string, Task> tasks_;
};

class Journal {
public:
    Journal();
    void record(const std::vector<Task> &tasks);
    bool rollback(i64 steps, std::vector<Task> &restored);
    size_t depth() const;
private:
    std::vector<std::vector<Task>> snapshots_;
};

struct OperationEngine {
    Registry registry;
    Journal journal;
    std::vector<std::string> create(const std::map<std::string, std::string> &args);
    std::vector<std::string> update(const std::map<std::string, std::string> &args);
    std::vector<std::string> remove(const std::map<std::string, std::string> &args);
    std::vector<std::string> rollback(const std::map<std::string, std::string> &args);
};

std::vector<Task> order_tasks(std::vector<Task> tasks, const std::string &mode);
std::vector<Task> filter_tasks(const std::vector<Task> &tasks, i64 min_priority,
                               i64 max_deadline, const std::string &mode,
                               i64 limit);
std::vector<std::string> schedule_tasks(const std::vector<Task> &tasks,
                                        i64 start, i64 days, i64 capacity);

struct Stats {
    i64 total = 0;
    i64 mean_duration = 0;
    i64 median_duration = 0;
    i64 mean_priority = 0;
    i64 p90_priority = 0;
    i64 high_priority = 0;
};

Stats summarize(const std::vector<Task> &tasks);
std::string render_report(const Stats &stats);
} // namespace engine
