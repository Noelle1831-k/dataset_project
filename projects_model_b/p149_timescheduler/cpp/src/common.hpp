#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class ErrorCode {
    Syntax,
    Range,
    Field,
    Duplicate,
    NotFound,
    Conflict,
    State,
    NoHistory,
    UnknownCommand,
    Internal,
};

struct CommandError {
    ErrorCode code;
};

struct Task {
    std::string id;
    std::string title;
    i64 priority = 0;
    i64 duration = 0;
    std::string status = "PENDING";
    i64 start = -1;
};

struct Snapshot {
    std::vector<Task> items;
};

struct FilterSpec {
    bool has_status = false;
    std::string status;
    int scheduled_mode = -1;
    i64 pmin = 0;
    i64 pmax = 100;
    std::string sort_key = "id";
    bool descending = false;
    i64 limit = 100;
};

constexpr i64 PRIORITY_MIN = 0;
constexpr i64 PRIORITY_MAX = 100;
constexpr i64 DURATION_MIN = 1;
constexpr i64 DURATION_MAX = 1440;
constexpr i64 DAY_MINUTES = 1440;

std::vector<std::string> lex_tokenize(const std::string &line);
i64 lex_integer(const std::string &text, i64 low, i64 high);
std::string lex_id(const std::string &text);
std::string lex_title(const std::string &text);
std::string lex_status(const std::string &text);
FilterSpec lex_filter(const std::vector<std::string> &tokens);

Task dom_make_task(const std::string &id, const std::string &title, i64 priority, i64 duration);
bool dom_scheduled(const Task &task);
i64 dom_end(const Task &task);
bool dom_overlap(i64 first_start, i64 first_end, i64 second_start, i64 second_end);
bool dom_conflict(const Task &first, const Task &second);
bool dom_valid_status(const std::string &status);
std::string dom_render(const Task &task);
const char *dom_error_name(ErrorCode code);

class Registry {
public:
    void add(const Task &task);
    Task *find(const std::string &task_id);
    const Task *find(const std::string &task_id) const;
    void put(const Task &task);
    bool erase(const std::string &task_id);
    std::vector<Task> all() const;
    std::size_t count() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snapshot);
    bool has_conflict(const Task &task) const;
    i64 scheduled_count() const;
    i64 scheduled_minutes() const;

private:
    std::unordered_map<std::string, Task> items_;
};

class Journal {
public:
    void remember(const Registry &registry);
    std::size_t available() const;
    void rollback(Registry &registry, i64 count);
    void clear();

private:
    std::vector<Snapshot> snapshots_;
};

class OperationEngine {
public:
    explicit OperationEngine(Registry &registry, Journal &journal);
    void register_task(const Task &task);
    void update(const std::string &task_id, const std::string &field, const std::string &value);
    void update_number(const std::string &task_id, const std::string &field, i64 value);
    void schedule(const std::string &task_id, i64 start);
    void remove(const std::string &task_id);
    void rollback(i64 count);

private:
    void checkpoint();
    Registry &registry_;
    Journal &journal_;
};

std::vector<std::string> srch_filter(const std::vector<Task> &tasks, const FilterSpec &spec);
std::vector<std::string> srch_leaderboard(const std::vector<Task> &tasks, i64 count);

std::string met_report(const std::vector<Task> &tasks);

int main_loop();

}  // namespace engine
