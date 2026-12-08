#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <initializer_list>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Args = std::map<std::string, std::string>;

constexpr i64 PRIORITY_MIN = 0;
constexpr i64 PRIORITY_MAX = 100;
constexpr i64 DURATION_MIN = 1;
constexpr i64 DURATION_MAX = 480;
constexpr i64 HORIZON_END = 10080;

enum class TaskStatus { Scheduled, Unscheduled };
enum class Status { Ok, BadArg, NotFound, Empty };

struct ProtocolError : std::exception {
    std::string code;
    explicit ProtocolError(const std::string &value) : code(value) {}
    const char *what() const noexcept override { return code.c_str(); }
};

struct ParsedLine {
    bool blank = false;
    std::string command;
    Args args;
};

struct TaskRecord {
    std::string id;
    std::string name;
    i64 prio = 0;
    i64 dur = 0;
    i64 deadline = 0;
    i64 start = -1;
};

struct Task {
    std::string id;
    std::string name;
    i64 prio = 0;
    i64 dur = 0;
    i64 deadline = 0;
    i64 start = -1;

    i64 endTime() const { return start < 0 ? -1 : start + dur; }
    bool scheduled() const { return start >= 0; }
    TaskStatus status() const {
        return scheduled() ? TaskStatus::Scheduled : TaskStatus::Unscheduled;
    }
    Task clone() const { return Task{id, name, prio, dur, deadline, start}; }
    TaskRecord toRecord() const;
};

Task taskFromRecord(const TaskRecord &record);
bool validValues(const std::string &name, i64 prio, i64 dur, i64 deadline);
bool validWindow(i64 begin, i64 end);
bool fitsWindow(i64 start, i64 dur, i64 begin, i64 end);
bool overlaps(i64 start, i64 dur, i64 otherStart, i64 otherDur);
bool intervalConflicts(i64 start, i64 dur,
                       const std::vector<std::pair<i64, i64>> &reservations);

ParsedLine parseLine(const std::string &line);
i64 parseInt(const std::string &text);
std::string parseId(const std::string &text);
void requireKeys(const Args &args,
                 std::initializer_list<std::string> required,
                 std::initializer_list<std::string> optional = {});

struct Snapshot {
    i64 windowBegin = 0;
    i64 windowEnd = HORIZON_END;
    std::vector<TaskRecord> tasks;
};

class Registry {
public:
    void add(const Task &task);
    Task *get(const std::string &taskId);
    const Task *get(const std::string &taskId) const;
    bool contains(const std::string &taskId) const;
    bool remove(const std::string &taskId);
    std::vector<Task> allTasks() const;
    void replace(const Task &task);
    std::vector<std::pair<i64, i64>> reservations(const std::string &excludeId = "") const;
    Snapshot snapshot() const;
    void restore(const Snapshot &state);
    std::pair<size_t, size_t> counts() const;
    i64 windowBegin() const { return windowBegin_; }
    i64 windowEnd() const { return windowEnd_; }
    void setWindow(i64 begin, i64 end);

private:
    std::unordered_map<std::string, Task> tasks_;
    i64 windowBegin_ = 0;
    i64 windowEnd_ = HORIZON_END;
};

class Journal {
public:
    void push(const Snapshot &snapshot);
    size_t depth() const;
    bool rollback(size_t steps, size_t &applied, Snapshot &restored);
    void clear();

private:
    std::vector<Snapshot> records_;
};

class OperationEngine {
public:
    Registry repo;
    Journal history;
    std::vector<std::string> registerTask(const Args &args);
    std::vector<std::string> updateTask(const Args &args);
    std::vector<std::string> removeTask(const Args &args);
    std::vector<std::string> setWindow(const Args &args);
    std::vector<std::string> scheduleTask(const Args &args);
    std::vector<std::string> rollback(const Args &args);
};

struct FilterSpec {
    bool hasPredicate = false;
    std::string field;
    std::string op;
    i64 value = 0;
    std::string status = "ALL";
    std::string sort = "id";
    std::string order = "asc";
    bool hasLimit = false;
    i64 limit = 0;
};

FilterSpec buildFilter(const Args &args);
bool filterMatches(i64 value, const std::string &op, i64 target);
std::vector<Task> applyFilter(std::vector<Task> tasks, const FilterSpec &spec);

std::string formatTask(const Task &task);
std::string calculateReport(const std::vector<Task> &tasks, i64 windowBegin,
                            i64 windowEnd);
std::vector<std::string> renderTasks(const std::vector<Task> &tasks);
std::vector<std::string> renderReport(const std::vector<Task> &tasks, i64 windowBegin,
                                      i64 windowEnd);

}  // namespace engine
