#include "common.hpp"

namespace engine {
using namespace std;

string statusName(TaskStatus status) {
    if (status == TaskStatus::Active) {
        return "ACTIVE";
    }
    if (status == TaskStatus::Complete) {
        return "COMPLETE";
    }
    return "OPEN";
}

TaskStatus statusFromName(const string &name) {
    if (name == "ACTIVE") {
        return TaskStatus::Active;
    }
    if (name == "COMPLETE") {
        return TaskStatus::Complete;
    }
    return TaskStatus::Open;
}

Employee makeEmployee(const string &ident, const string &name, i64 skill,
                      i64 capacity) {
    Employee employee;
    employee.ident = ident;
    employee.name = name;
    employee.skill = skill;
    employee.capacity = capacity;
    return employee;
}

Task makeTask(const string &ident, const string &title, i64 skill, i64 effort,
              i64 priority) {
    Task task;
    task.ident = ident;
    task.title = title;
    task.skill = skill;
    task.effort = effort;
    task.priority = priority;
    return task;
}

bool isOpen(const Task &task) { return task.status == TaskStatus::Open; }
bool isActive(const Task &task) { return task.status == TaskStatus::Active; }
bool isComplete(const Task &task) { return task.status == TaskStatus::Complete; }

string eligibility(const Employee &employee, const Task &task) {
    if (employee.skill < task.skill) {
        return "SKILL";
    }
    if (employee.load + task.effort > employee.capacity) {
        return "CAPACITY";
    }
    return "";
}

void bind(Employee &employee, Task &task) {
    task.owner = employee.ident;
    task.status = TaskStatus::Active;
    employee.load += task.effort;
    employee.tasks += 1;
}

void release(Employee &employee, Task &task) {
    task.owner.clear();
    task.status = TaskStatus::Open;
    employee.load -= task.effort;
    if (employee.load < 0) {
        employee.load = 0;
    }
    if (employee.tasks > 0) {
        employee.tasks -= 1;
    }
}

TaskStatus advance(Task &task, i64 delta) {
    task.progress += delta;
    if (task.progress > kProgressMax) {
        task.progress = kProgressMax;
    }
    if (task.progress >= kProgressMax) {
        task.status = TaskStatus::Complete;
    }
    return task.status;
}

}  // namespace engine
