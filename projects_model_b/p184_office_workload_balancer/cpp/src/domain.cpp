#include "common.hpp"

using namespace std;
using namespace engine;

Employee engine::make_employee(const string &emp_id, const string &name, i64 capacity, i64 skill) {
    Employee employee;
    employee.emp_id = emp_id;
    employee.name = name;
    employee.capacity = capacity;
    employee.skill = skill;
    return employee;
}

Task engine::make_task(const string &task_id, const string &emp_id, i64 effort, i64 priority) {
    Task task;
    task.task_id = task_id;
    task.emp_id = emp_id;
    task.effort = effort;
    task.priority = priority;
    task.status = "OPEN";
    return task;
}

i64 engine::active_effort(const vector<const Task *> &tasks) {
    i64 total = 0;
    for (const Task *task : tasks) {
        if (task->status == "OPEN") total += task->effort;
    }
    return total;
}

i64 engine::utilization(i64 load, i64 capacity) {
    if (capacity <= 0) return 0;
    return (load * 10000) / capacity;
}

bool engine::has_room(const Employee &employee, i64 current_load, i64 effort) {
    return current_load + effort <= employee.capacity;
}
