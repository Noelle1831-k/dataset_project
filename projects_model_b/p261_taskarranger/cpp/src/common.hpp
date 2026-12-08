#pragma once
#include <algorithm>
#include <climits>
#include <cstdint>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using Fields = std::map<std::string, std::string>;

class CliError : public std::runtime_error {
public:
    explicit CliError(const std::string &code) : std::runtime_error(code), code_(code) {}
    const std::string &code() const { return code_; }
private:
    std::string code_;
};

struct Line {
    bool blank = false;
    std::string command;
    Fields fields;
};

enum class Status { Ok, BadArg, NotFound, Empty };

Line tokenize(const std::string &line);
i64 parseInt(const std::string &text, i64 low, i64 high);
void permit(const Fields &fields, const std::vector<std::string> &names);
void need(const Fields &fields, const std::vector<std::string> &names);
void exact(const Fields &fields, const std::vector<std::string> &names);

struct Task {
    i64 id = 0;
    std::string title;
    std::string category;
    i64 priority = 0;
    i64 duration = 0;
    i64 deadline = 0;
    std::string status = "PENDING";
    i64 start = -1;
};

struct UpdateValue {
    bool numeric = false;
    i64 number = 0;
    std::string text;
};

Task buildTask(const Fields &fields);
Task cloneTask(const Task &task);
std::string parseTitle(const std::string &text);
std::string parseCategory(const std::string &text);
std::string parseStatus(const std::string &text);
UpdateValue decodeUpdate(const std::string &key, const std::string &value);
void assignField(Task &task, const std::string &key, const UpdateValue &value);

class Repository {
public:
    bool add(const Task &task);
    Task *get(i64 taskId);
    bool remove(i64 taskId);
    i64 count() const;
    std::vector<Task *> tasks();
    std::vector<Task> snapshot() const;
    void restore(const std::vector<Task> &snapshot);
    std::pair<i64, i64> counts() const;
    i64 totalDuration() const;
private:
    std::map<i64, Task> items_;
};

class Journal {
public:
    void capture(const Repository &repository);
    i64 depth() const;
    bool canRollback(i64 steps) const;
    i64 rollback(Repository &repository, i64 steps);
private:
    const std::vector<Task> &selectTarget(i64 steps) const;
    std::vector<std::vector<Task>> snapshots_;
};

class OperationEngine {
public:
    OperationEngine(Repository &repository, Journal &journal);
    std::vector<std::string> registerTask(const Fields &fields);
    std::vector<std::string> update(const Fields &fields);
    std::vector<std::string> remove(const Fields &fields);
    std::vector<std::string> schedule(const Fields &fields);
    std::vector<std::string> rollback(const Fields &fields);
    Repository &repository();
private:
    Repository &repository_;
    Journal &journal_;
};

struct FilterSpec {
    bool hasCategory = false;
    bool hasStatus = false;
    bool hasMinPriority = false;
    std::string category;
    std::string status;
    i64 minPriority = 0;
};

FilterSpec readFilter(const Fields &fields);
std::vector<Task *> selectTasks(const std::vector<Task *> &tasks, const FilterSpec &spec);
std::string renderTask(const Task &task);
std::vector<std::string> filterLines(const std::vector<Task *> &tasks, const Fields &fields);

struct Metrics {
    i64 total = 0;
    i64 pending = 0;
    i64 planned = 0;
    i64 duration = 0;
    i64 average = 0;
    i64 median = 0;
    i64 p90 = 0;
};

Metrics computeMetrics(const std::vector<Task *> &tasks);
std::vector<std::string> reportLines(const std::vector<Task *> &tasks);

std::pair<std::vector<std::string>, bool> route(const std::string &command,
                                               const Fields &fields,
                                               OperationEngine &engine);
int run();
}
