#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct CommandError {
    std::string code;
    explicit CommandError(std::string value) : code(std::move(value)) {}
};

struct Line {
    std::string verb;
    std::vector<std::string> args;
};

struct Task {
    std::string id;
    std::string title;
    int priority = 1;
    i64 estimate = 0;
    i64 spent = 0;
    std::string status() const;
    bool is_complete() const;
    i64 progress_bps() const;
    i64 remaining() const;
};

struct Counts {
    int open = 0;
    int active = 0;
    int done = 0;
};

struct Totals {
    i64 estimate = 0;
    i64 spent = 0;
};

struct TaskRegistry {
    std::unordered_map<std::string, Task> data;
    bool add(const Task& task);
    const Task* get(const std::string& id) const;
    Task* get(const std::string& id);
    bool remove(const std::string& id);
    std::vector<Task> all() const;
    Counts counts() const;
    Totals totals() const;
    std::unordered_map<std::string, Task> snapshot() const;
    void restore(const std::unordered_map<std::string, Task>& image);
};

class JournalLog {
public:
    void record(const std::unordered_map<std::string, Task>& image, const std::string& label);
    std::size_t size() const;
    std::vector<std::string> labels() const;
    std::pair<int, int> rollback(int amount, TaskRegistry& registry);
private:
    std::vector<std::pair<std::string, std::unordered_map<std::string, Task>>> entries_;
};

class OperationEngine {
public:
    OperationEngine(TaskRegistry& registry, JournalLog& journal);
    std::vector<std::string> register_task(const std::string& id, const std::string& title,
                                           int priority, i64 estimate);
    std::vector<std::string> update(const std::string& id, int priority, i64 estimate);
    std::vector<std::string> progress(const std::string& id, i64 minutes);
    std::vector<std::string> remove(const std::string& id);
    std::vector<std::string> rollback(int amount);
private:
    TaskRegistry& registry_;
    JournalLog& journal_;
};

std::optional<Line> lex_line(const std::string& raw);
i64 parse_int(const std::string& token, i64 low, i64 high);
void require_arity(const std::vector<std::string>& args, std::size_t expected);
std::string parse_name(const std::string& token, std::size_t limit);
std::string parse_status(const std::string& token, bool allow_all);

std::vector<Task> filter_tasks(const std::vector<Task>& tasks, const std::string& status,
                               int low, int high, int limit);
i64 median_priority(const std::vector<int>& values);
i64 percentile_90(const std::vector<i64>& values);
std::string render_report(const TaskRegistry& registry);
std::string render_task(const Task& task);
}
