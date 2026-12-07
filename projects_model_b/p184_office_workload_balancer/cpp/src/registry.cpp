#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add_employee(const Employee &employee) {
    if (employees.find(employee.emp_id) != employees.end()) return false;
    employees.emplace(employee.emp_id, employee);
    return true;
}

bool Registry::add_task(const Task &task) {
    if (tasks.find(task.task_id) != tasks.end() || employees.find(task.emp_id) == employees.end()) {
        return false;
    }
    tasks.emplace(task.task_id, task);
    return true;
}

Employee *Registry::employee(const string &emp_id) {
    auto found = employees.find(emp_id);
    return found == employees.end() ? nullptr : &found->second;
}

const Employee *Registry::employee(const string &emp_id) const {
    auto found = employees.find(emp_id);
    return found == employees.end() ? nullptr : &found->second;
}

Task *Registry::task(const string &task_id) {
    auto found = tasks.find(task_id);
    return found == tasks.end() ? nullptr : &found->second;
}

const Task *Registry::task(const string &task_id) const {
    auto found = tasks.find(task_id);
    return found == tasks.end() ? nullptr : &found->second;
}

vector<const Task *> Registry::employee_tasks(const string &emp_id) const {
    vector<const Task *> owned;
    for (const auto &entry : tasks) {
        if (entry.second.emp_id == emp_id) owned.push_back(&entry.second);
    }
    return owned;
}

i64 Registry::load(const string &emp_id) const {
    return active_effort(employee_tasks(emp_id));
}

Counts Registry::counts() const {
    Counts result;
    result.employees = static_cast<i64>(employees.size());
    result.tasks = static_cast<i64>(tasks.size());
    for (const auto &entry : tasks) {
        if (entry.second.status == "OPEN") result.open += 1;
    }
    return result;
}

vector<const Employee *> Registry::sorted_employees() const {
    vector<const Employee *> result;
    for (const auto &entry : employees) result.push_back(&entry.second);
    return result;
}

Snapshot Registry::snapshot() const {
    Snapshot copy;
    copy.employees = employees;
    copy.tasks = tasks;
    return copy;
}

void Registry::restore(const Snapshot &saved) {
    employees = saved.employees;
    tasks = saved.tasks;
}
