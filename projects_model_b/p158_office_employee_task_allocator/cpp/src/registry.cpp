#include "common.hpp"

namespace engine {
using namespace std;

void Registry::addEmployee(const Employee &employee) {
    if (employees_.count(employee.ident) != 0) {
        fail("DUPLICATE");
    }
    employees_[employee.ident] = employee;
}

void Registry::addTask(const Task &task) {
    if (tasks_.count(task.ident) != 0) {
        fail("DUPLICATE");
    }
    tasks_[task.ident] = task;
}

Employee &Registry::getEmployee(const string &ident) {
    auto found = employees_.find(ident);
    if (found == employees_.end()) {
        fail("NOT_FOUND");
    }
    return found->second;
}

Task &Registry::getTask(const string &ident) {
    auto found = tasks_.find(ident);
    if (found == tasks_.end()) {
        fail("NOT_FOUND");
    }
    return found->second;
}

void Registry::dropEmployee(const string &ident) { employees_.erase(ident); }
void Registry::dropTask(const string &ident) { tasks_.erase(ident); }

void Registry::restoreEmployee(const Employee &employee) {
    employees_[employee.ident] = employee;
}

void Registry::restoreTask(const Task &task) { tasks_[task.ident] = task; }

vector<Employee *> Registry::orderedEmployees() {
    vector<Employee *> rows;
    rows.reserve(employees_.size());
    for (auto &entry : employees_) {
        rows.push_back(&entry.second);
    }
    sort(rows.begin(), rows.end(),
         [](const Employee *left, const Employee *right) {
             return left->ident < right->ident;
         });
    return rows;
}

vector<Task *> Registry::orderedTasks() {
    vector<Task *> rows;
    rows.reserve(tasks_.size());
    for (auto &entry : tasks_) {
        rows.push_back(&entry.second);
    }
    sort(rows.begin(), rows.end(),
         [](const Task *left, const Task *right) {
             return left->ident < right->ident;
         });
    return rows;
}

Counts Registry::counts() const {
    Counts result;
    result.employees = static_cast<i64>(employees_.size());
    result.tasks = static_cast<i64>(tasks_.size());
    for (const auto &entry : tasks_) {
        const Task &task = entry.second;
        if (isOpen(task)) {
            result.open += 1;
        } else if (isActive(task)) {
            result.active += 1;
        } else if (isComplete(task)) {
            result.complete += 1;
        }
    }
    return result;
}

i64 Registry::assignedEffort() const {
    i64 total = 0;
    for (const auto &entry : tasks_) {
        if (isActive(entry.second)) {
            total += entry.second.effort;
        }
    }
    return total;
}

i64 Registry::totalCapacity() const {
    i64 total = 0;
    for (const auto &entry : employees_) {
        total += entry.second.capacity;
    }
    return total;
}

}  // namespace engine
