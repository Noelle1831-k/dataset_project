#ifndef FLEXI_COMMON_HPP
#define FLEXI_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <initializer_list>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct ParseError {
    std::string code;
};

struct Task {
    int id = 0;
    std::string title;
    int priority = 0;
    int duration = 0;
    int window_start = 0;
    int window_end = 0;
    std::string category;
    std::string status;
    int slot_start = -1;
};

struct Parsed {
    std::string command;
    std::map<std::string, std::string> pairs;
    std::string error;
    bool blank = false;
};

struct Reply {
    bool ok = false;
    std::vector<std::string> lines;
};

struct TaskPatch {
    bool has_title = false, has_priority = false, has_duration = false;
    bool has_window = false, has_category = false, has_status = false;
    std::string title, category, status;
    int priority = 0, duration = 0, window_start = 0, window_end = 0;
};

struct FilterSpec {
    bool has_category = false, has_status = false, has_priority = false;
    bool has_priority_min = false, has_priority_max = false;
    bool has_window = false, has_min_slack = false;
    std::string category, status;
    int priority = 0, priority_min = 0, priority_max = 0;
    int window_start = 0, window_end = 0, min_slack = 0;
};

Parsed lexer_tokenize(const std::string &line);
i64 parse_int(const std::string &text, i64 low, i64 high);
std::pair<int, int> parse_window(const std::string &text);
std::string parse_enum(const std::string &text, const std::set<std::string> &choices);
std::string parse_title(const std::string &text);
void require_keys(const std::map<std::string, std::string> &pairs,
                  std::initializer_list<std::string> keys);

bool is_category(const std::string &value);
bool is_status(const std::string &value);
int slot_end(const Task &task);
int task_slack(const Task &task);
bool occupies(const Task &task);
bool overlaps(int start_a, int end_a, int start_b, int end_b);
void validate_task(const Task &task);
Reply ok_reply(const std::string &line);
Reply error_reply(const std::string &code);

class Registry {
public:
    bool has(int id) const;
    Task *get(int id);
    const Task *get(int id) const;
    void add(const Task &task);
    void replace(const Task &task);
    bool remove(int id);
    std::vector<Task> all_tasks() const;
    std::vector<Task> active_tasks() const;
    std::vector<Task> snapshot() const;
    void restore(const std::vector<Task> &snapshot);
    int occupied_minutes() const;
    int size() const;
private:
    std::map<int, Task> items_;
};

class JournalLog {
public:
    explicit JournalLog(Registry &registry);
    void record(const std::vector<Task> &snapshot);
    int depth() const;
    bool can_rollback(int steps) const;
    size_t restore_index(int steps) const;
    Reply rollback(int steps);
private:
    Registry &registry_;
    std::vector<std::vector<Task>> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    int find_slot(const Task &task, int ignore_id) const;
    Reply register_task(const Task &task);
    Reply update(int id, const TaskPatch &patch);
    Reply remove(int id);
private:
    Registry &registry_;
    JournalLog &journal_;
};

std::vector<Task> filter_tasks(const std::vector<Task> &tasks, const FilterSpec &spec);
std::vector<Task> leaderboard(const std::vector<Task> &tasks, const std::string &metric,
                              int count, const std::string &category, const std::string &status);
int metric_value(const Task &task, const std::string &metric);
std::string render_task(const Task &task);
std::string render_rank(int position, const Task &task, const std::string &metric, int value);
std::string report_line(const std::vector<Task> &tasks);
} // namespace engine

#endif
