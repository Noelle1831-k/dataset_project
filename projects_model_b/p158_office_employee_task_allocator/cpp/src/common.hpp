#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <functional>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Fields = std::map<std::string, std::string>;

struct CliError {
    std::string code;
};

[[noreturn]] void fail(const std::string &code);

constexpr i64 kSkillMin = 0;
constexpr i64 kSkillMax = 100;
constexpr i64 kCapacityMin = 0;
constexpr i64 kCapacityMax = 80;
constexpr i64 kEffortMin = 1;
constexpr i64 kEffortMax = 40;
constexpr i64 kPriorityMin = 1;
constexpr i64 kPriorityMax = 5;
constexpr i64 kProgressMax = 100;

enum class TaskStatus { Open = 0, Active = 1, Complete = 2 };

struct Employee {
    std::string ident;
    std::string name;
    i64 skill = 0;
    i64 capacity = 0;
    i64 load = 0;
    i64 tasks = 0;
};

struct Task {
    std::string ident;
    std::string title;
    i64 skill = 0;
    i64 effort = 0;
    i64 priority = 0;
    i64 progress = 0;
    TaskStatus status = TaskStatus::Open;
    std::string owner;
};

struct Counts {
    i64 employees = 0;
    i64 tasks = 0;
    i64 open = 0;
    i64 active = 0;
    i64 complete = 0;
};

std::string statusName(TaskStatus status);
TaskStatus statusFromName(const std::string &name);

Employee makeEmployee(const std::string &ident, const std::string &name,
                      i64 skill, i64 capacity);
Task makeTask(const std::string &ident, const std::string &title,
              i64 skill, i64 effort, i64 priority);

bool isOpen(const Task &task);
bool isActive(const Task &task);
bool isComplete(const Task &task);

std::string eligibility(const Employee &employee, const Task &task);
void bind(Employee &employee, Task &task);
void release(Employee &employee, Task &task);
TaskStatus advance(Task &task, i64 delta);

class Registry {
public:
    void addEmployee(const Employee &employee);
    void addTask(const Task &task);
    Employee &getEmployee(const std::string &ident);
    Task &getTask(const std::string &ident);
    void dropEmployee(const std::string &ident);
    void dropTask(const std::string &ident);
    void restoreEmployee(const Employee &employee);
    void restoreTask(const Task &task);
    std::vector<Employee *> orderedEmployees();
    std::vector<Task *> orderedTasks();
    Counts counts() const;
    i64 assignedEffort() const;
    i64 totalCapacity() const;

private:
    std::unordered_map<std::string, Employee> employees_;
    std::unordered_map<std::string, Task> tasks_;
};

struct Record {
    std::string op;
    std::string ident;
    std::string task;
    std::string emp;
    std::string owner;
    std::string name;
    std::string title;
    std::string status;
    i64 skill = 0;
    i64 capacity = 0;
    i64 load = 0;
    i64 tasks = 0;
    i64 effort = 0;
    i64 priority = 0;
    i64 progress = 0;
    i64 freed = 0;
};

class Journal {
public:
    explicit Journal(Registry &registry);
    void push(const Record &record);
    std::size_t depth() const;
    i64 rollback(i64 count);

private:
    void replay(const Record &record);
    Registry &registry_;
    std::vector<Record> records_;
};

class Operations {
public:
    Operations(Registry &registry, Journal &journal);
    std::vector<std::string> registerEmployee(const Fields &fields);
    std::vector<std::string> addTask(const Fields &fields);
    std::vector<std::string> assignTask(const Fields &fields);
    std::vector<std::string> autoSchedule(const Fields &fields);
    std::vector<std::string> progressTask(const Fields &fields);
    std::vector<std::string> removeEntity(const Fields &fields);

private:
    std::vector<std::string> removeEmployee(const std::string &ident);
    std::vector<std::string> removeTask(const std::string &ident);
    Registry &registry_;
    Journal &journal_;
};

std::vector<std::string> tokenize(const std::string &line);
Fields parseFields(const std::vector<std::string> &tokens);
void checkKeys(const Fields &fields, const std::vector<std::string> &allowed);
bool hasKey(const Fields &fields, const std::string &key);
i64 requireInt(const Fields &fields, const std::string &key, i64 low, i64 high);
i64 optionalInt(const Fields &fields, const std::string &key, i64 low, i64 high,
                i64 fallback);
std::string requireStr(const Fields &fields, const std::string &key,
                       std::size_t maxLength);
std::string optionalEnum(const Fields &fields, const std::string &key,
                         const std::vector<std::string> &choices,
                         const std::string &fallback);

std::vector<std::string> filterTasks(const Fields &fields, Registry &registry);
std::vector<std::string> buildReport(Registry &registry);

int run(std::istream &input, std::ostream &output);

}  // namespace engine

#endif
