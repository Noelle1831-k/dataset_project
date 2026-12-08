#ifndef TASKTRACKER_COMMON_HPP
#define TASKTRACKER_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 MIN_PRIORITY = 1;
constexpr i64 MAX_PRIORITY = 5;
constexpr i64 MIN_DURATION = 1;
constexpr i64 MAX_DURATION = 480;
constexpr i64 MIN_START = 0;
constexpr i64 MAX_MINUTE = 1440;
constexpr i64 MIN_PROGRESS = 0;
constexpr i64 MAX_PROGRESS = 100;

enum class Status {
    Ok,
    BadArg,
    BadRange,
    BadField,
    NotFound,
    Empty,
    Duplicate,
    Conflict,
    Unknown
};

struct Task {
    std::string id;
    std::string title;
    i64 priority = 0;
    i64 duration = 0;
    i64 start = 0;
    i64 progress = 0;
};

struct Filter {
    std::string status = "ANY";
    bool has_priority = false;
    bool has_min_priority = false;
    bool has_min_start = false;
    bool has_max_start = false;
    i64 priority = 0;
    i64 min_priority = 0;
    i64 min_start = 0;
    i64 max_start = 0;
};

std::vector<std::string> split_tokens(const std::string &line);
Status parse_uint(const std::string &text, i64 low, i64 high, i64 &out);
bool parse_pair(const std::string &token, std::string &key, std::string &value);
const char *status_code(Status status);

bool valid_atom(const std::string &text, std::size_t limit);
Task make_task(const std::string &id, const std::string &title, i64 priority,
               i64 duration, i64 start);
i64 task_end(const Task &task);
std::string task_status(const Task &task);
i64 task_score(const Task &task);
bool overlaps(const Task &left, const Task &right);
Status validate_task(const Task &task);

struct Registry {
    std::unordered_map<std::string, Task> tasks;

    bool add(const Task &task);
    bool replace(const Task &task);
    Task *get(const std::string &id);
    const Task *get(const std::string &id) const;
    bool remove(const std::string &id);
    std::vector<Task> snapshot() const;
    void restore(const std::vector<Task> &state);
    std::vector<Task> all_tasks() const;
    std::size_t count() const;
    bool valid_ident(const std::string &id) const;
};

struct Journal {
    std::deque<std::vector<Task>> snapshots;

    void push(const std::vector<Task> &state);
    std::size_t size() const;
    bool can_rollback(i64 amount) const;
    bool rollback(i64 amount, std::vector<Task> &state);
};

struct OperationEngine {
    Registry *registry;
    Journal *journal;

    Status register_task(const std::vector<std::string> &words, std::string &out);
    Status update_task(const std::string &id,
                       const std::vector<std::string> &pairs,
                       std::string &out);
    Status remove_task(const std::string &id, std::string &out);
    Status rollback(i64 amount, std::string &out);

  private:
    bool conflict(const Task &candidate, const std::string &ignored) const;
};

Status parse_filter(const std::vector<std::string> &pairs, Filter &filter);
std::vector<Task> filter_tasks(const std::vector<Task> &tasks,
                               const Filter &filter);
std::vector<Task> rank_tasks(const std::vector<Task> &tasks, i64 limit);

std::string render_task(const Task &task);
std::string render_rank(i64 position, const Task &task);
std::string render_report(const std::vector<Task> &tasks);

}  // namespace engine

#endif
