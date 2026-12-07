#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <exception>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using i64 = long long;

namespace engine {

enum class Status {
    Ok, Syntax, UnknownCommand, Arg, Type, Domain, Conflict, NotFound, RollbackDepth
};

const char *status_code(Status status);

class ProtocolError : public std::exception {
public:
    explicit ProtocolError(Status value) : status(value) {}
    const char *what() const noexcept override { return status_code(status); }
    Status status;
};

using Args = std::unordered_map<std::string, std::string>;

std::vector<std::string> tokenize(const std::string &line);
Args parse_args(const std::vector<std::string> &tokens);
bool valid_name(const std::string &value, std::size_t limit = 12);
std::optional<i64> decode_int(const Args &args, const std::string &key, bool required = false);
void require_keys(const Args &args, std::initializer_list<const char *> allowed,
                  std::initializer_list<const char *> required);

struct Task {
    std::string task_id;
    i64 priority = 0;
    i64 effort = 0;
    i64 deadline = 0;
    std::string category;
};

i64 task_score(const Task &task);
Task make_task(const std::string &task_id, i64 priority, i64 effort,
               i64 deadline, const std::string &category);
Task task_from_args(const Args &args);
Task changed_task(const Task &task, const Args &args);

struct Snapshot {
    i64 version = 0;
    std::unordered_map<std::string, Task> tasks;
};

class Registry {
public:
    bool contains(const std::string &task_id) const;
    const Task *get(const std::string &task_id) const;
    void insert(const Task &task);
    void replace(const Task &task);
    bool remove(const std::string &task_id);
    std::vector<Task> all_tasks() const;
    std::size_t count() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &saved);
    i64 advance();
private:
    std::unordered_map<std::string, Task> tasks_;
    i64 version_ = 0;
};

class JournalLog {
public:
    void record(const Snapshot &snapshot);
    std::size_t depth() const;
    Snapshot rewind(i64 steps);
private:
    std::deque<Snapshot> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    std::string register_task(const Args &args);
    std::string update(const Args &args);
    std::string remove(const Args &args);
    std::string rollback(const Args &args);
    std::vector<Task> all_tasks() const;
private:
    Registry &registry_;
    JournalLog &journal_;
};

std::vector<Task> filter_tasks(const std::vector<Task> &tasks, const Args &args);
std::vector<Task> leaderboard(const std::vector<Task> &tasks, i64 k);

struct Metrics {
    i64 count = 0;
    i64 total_effort = 0;
    i64 mean_effort = 0;
    i64 median_effort = 0;
    i64 p90_effort = 0;
    i64 urgent = 0;
    std::string top_category = "none";
};

Metrics evaluate_metrics(const std::vector<Task> &tasks);
std::string task_line(const Task &task);
std::string rank_line(i64 position, const Task &task);
std::string report_line(const std::vector<Task> &tasks);

struct CommandResult {
    std::vector<std::string> lines;
    bool stop = false;
};

CommandResult handle_command(const std::string &command, const Args &args,
                             OperationEngine &engine);
int run_stream(std::istream &input);

} // namespace engine
