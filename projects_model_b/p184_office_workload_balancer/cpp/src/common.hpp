#ifndef OWB_COMMON_HPP
#define OWB_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <initializer_list>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, Syntax, Arg, Range, Duplicate, NotFound, Overload, Empty };
const char *error_code(Status status);

struct Employee {
    std::string emp_id;
    std::string name;
    i64 capacity = 0;
    i64 skill = 0;
};

struct Task {
    std::string task_id;
    std::string emp_id;
    i64 effort = 0;
    i64 priority = 0;
    std::string status;
};

struct Snapshot {
    std::map<std::string, Employee> employees;
    std::map<std::string, Task> tasks;
};

struct Counts {
    i64 employees = 0;
    i64 tasks = 0;
    i64 open = 0;
};

Status parse_line(const std::string &line, std::string &command, std::map<std::string, std::string> &args);
Status parse_int(const std::string &raw, i64 low, i64 high, i64 &value);
Status parse_id(const std::string &raw, std::string &value);
Status parse_name(const std::string &raw, std::string &value);
Status parse_status(const std::string &raw, std::string &value);
bool has_key(const std::map<std::string, std::string> &args, const std::string &key);
Status reject_extra(const std::map<std::string, std::string> &args,
                    std::initializer_list<const char *> allowed);

Employee make_employee(const std::string &emp_id, const std::string &name, i64 capacity, i64 skill);
Task make_task(const std::string &task_id, const std::string &emp_id, i64 effort, i64 priority);
i64 active_effort(const std::vector<const Task *> &tasks);
i64 utilization(i64 load, i64 capacity);
bool has_room(const Employee &employee, i64 current_load, i64 effort);

class Registry {
public:
    bool add_employee(const Employee &employee);
    bool add_task(const Task &task);
    Employee *employee(const std::string &emp_id);
    const Employee *employee(const std::string &emp_id) const;
    Task *task(const std::string &task_id);
    const Task *task(const std::string &task_id) const;
    std::vector<const Task *> employee_tasks(const std::string &emp_id) const;
    i64 load(const std::string &emp_id) const;
    Counts counts() const;
    std::vector<const Employee *> sorted_employees() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snapshot);
    std::map<std::string, Employee> employees;
    std::map<std::string, Task> tasks;
};

class Journal {
public:
    explicit Journal(std::size_t limit = 1000);
    void record(const Registry &registry);
    std::size_t depth() const;
    Status rollback(Registry &registry, i64 steps, std::vector<std::string> &out);

private:
    std::vector<Snapshot> snapshots_;
    std::size_t limit_;
};

class MetricsCalculator {
public:
    i64 mean_value(const std::vector<i64> &values) const;
    i64 median_value(const std::vector<i64> &values) const;
    i64 percentile90(const std::vector<i64> &values) const;
    std::string summary_line(const Registry &registry, const std::vector<i64> &loads) const;
    std::string employee_line(const Employee &employee, i64 load) const;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    Status apply_register(const std::map<std::string, std::string> &args, std::vector<std::string> &out);
    Status apply_assign(const std::map<std::string, std::string> &args, std::vector<std::string> &out);
    Status apply_update(const std::map<std::string, std::string> &args, std::vector<std::string> &out);
    Status apply_remove(const std::map<std::string, std::string> &args, std::vector<std::string> &out);

private:
    Registry &registry_;
    Journal &journal_;
};

Status apply_filter(const Registry &registry, const std::map<std::string, std::string> &args,
                    const MetricsCalculator &metrics, std::vector<std::string> &out);
Status run_leaderboard(const Registry &registry, const std::map<std::string, std::string> &args,
                       const MetricsCalculator &metrics, std::vector<std::string> &out);
} // namespace engine

#endif
