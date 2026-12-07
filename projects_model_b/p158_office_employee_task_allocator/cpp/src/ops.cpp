#include "common.hpp"

namespace engine {
using namespace std;

Operations::Operations(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

vector<string> Operations::registerEmployee(const Fields &fields) {
    checkKeys(fields, {"emp", "name", "skill", "capacity"});
    const string ident = requireStr(fields, "emp", 16);
    const string name = requireStr(fields, "name", 24);
    const i64 skill = requireInt(fields, "skill", kSkillMin, kSkillMax);
    const i64 capacity = requireInt(fields, "capacity", kCapacityMin, kCapacityMax);
    registry_.addEmployee(makeEmployee(ident, name, skill, capacity));
    Record record;
    record.op = "ADD_EMP";
    record.ident = ident;
    journal_.push(record);
    return {"OK REGISTER emp=" + ident + " skill=" + to_string(skill) +
            " capacity=" + to_string(capacity)};
}

vector<string> Operations::addTask(const Fields &fields) {
    checkKeys(fields, {"task", "title", "skill", "effort", "priority"});
    const string ident = requireStr(fields, "task", 16);
    const string title = requireStr(fields, "title", 24);
    const i64 skill = requireInt(fields, "skill", kSkillMin, kSkillMax);
    const i64 effort = requireInt(fields, "effort", kEffortMin, kEffortMax);
    const i64 priority = requireInt(fields, "priority", kPriorityMin, kPriorityMax);
    registry_.addTask(makeTask(ident, title, skill, effort, priority));
    Record record;
    record.op = "ADD_TASK";
    record.ident = ident;
    journal_.push(record);
    return {"OK ADD task=" + ident + " skill=" + to_string(skill) +
            " effort=" + to_string(effort) + " priority=" + to_string(priority)};
}

vector<string> Operations::assignTask(const Fields &fields) {
    checkKeys(fields, {"task", "emp"});
    const string taskId = requireStr(fields, "task", 16);
    const string empId = requireStr(fields, "emp", 16);
    Task &task = registry_.getTask(taskId);
    Employee &employee = registry_.getEmployee(empId);
    if (!isOpen(task)) {
        fail("STATE");
    }
    const string blocker = eligibility(employee, task);
    if (!blocker.empty()) {
        fail(blocker);
    }
    bind(employee, task);
    Record record;
    record.op = "BIND";
    record.task = taskId;
    record.emp = empId;
    journal_.push(record);
    return {"OK ASSIGN task=" + taskId + " emp=" + empId +
            " load=" + to_string(employee.load) + "/" + to_string(employee.capacity)};
}

vector<string> Operations::autoSchedule(const Fields &fields) {
    checkKeys(fields, {});
    vector<Task *> backlog = registry_.orderedTasks();
    backlog.erase(remove_if(backlog.begin(), backlog.end(),
                            [](const Task *task) { return !isOpen(*task); }),
                  backlog.end());
    sort(backlog.begin(), backlog.end(), [](const Task *left, const Task *right) {
        if (left->priority != right->priority) {
            return left->priority > right->priority;
        }
        if (left->skill != right->skill) {
            return left->skill > right->skill;
        }
        return left->ident < right->ident;
    });
    const vector<Employee *> employees = registry_.orderedEmployees();
    vector<string> lines;
    i64 assigned = 0;
    i64 skipped = 0;
    for (Task *task : backlog) {
        Employee *best = nullptr;
        for (Employee *employee : employees) {
            if (!eligibility(*employee, *task).empty()) {
                continue;
            }
            if (best == nullptr) {
                best = employee;
                continue;
            }
            const i64 surplus = employee->skill - task->skill;
            const i64 bestSurplus = best->skill - task->skill;
            const bool lower = surplus < bestSurplus;
            const bool tied = surplus == bestSurplus &&
                              (employee->load < best->load ||
                               (employee->load == best->load &&
                                employee->ident < best->ident));
            if (lower || tied) {
                best = employee;
            }
        }
        if (best == nullptr) {
            skipped += 1;
            continue;
        }
        bind(*best, *task);
        Record record;
        record.op = "BIND";
        record.task = task->ident;
        record.emp = best->ident;
        journal_.push(record);
        assigned += 1;
        lines.push_back("ASSIGN task=" + task->ident + " emp=" + best->ident +
                        " load=" + to_string(best->load) + "/" +
                        to_string(best->capacity));
    }
    lines.push_back("AUTO assigned=" + to_string(assigned) +
                    " skipped=" + to_string(skipped));
    return lines;
}

vector<string> Operations::progressTask(const Fields &fields) {
    checkKeys(fields, {"task", "delta"});
    const string taskId = requireStr(fields, "task", 16);
    const i64 delta = requireInt(fields, "delta", 1, 100);
    Task &task = registry_.getTask(taskId);
    if (!isActive(task)) {
        fail("STATE");
    }
    Record record;
    record.op = "PROGRESS";
    record.task = taskId;
    record.progress = task.progress;
    record.status = statusName(task.status);
    record.emp = task.owner;
    const TaskStatus status = advance(task, delta);
    if (status == TaskStatus::Complete) {
        Employee &employee = registry_.getEmployee(task.owner);
        employee.load -= task.effort;
        if (employee.load < 0) {
            employee.load = 0;
        }
        record.freed = task.effort;
    }
    journal_.push(record);
    return {"OK PROGRESS task=" + taskId + " progress=" + to_string(task.progress) +
            " status=" + statusName(task.status)};
}

vector<string> Operations::removeEntity(const Fields &fields) {
    checkKeys(fields, {"emp", "task"});
    if (fields.empty()) {
        fail("MISSING_ARG");
    }
    if (fields.size() > 1) {
        fail("SYNTAX");
    }
    if (hasKey(fields, "emp")) {
        return removeEmployee(requireStr(fields, "emp", 16));
    }
    return removeTask(requireStr(fields, "task", 16));
}

vector<string> Operations::removeEmployee(const string &ident) {
    Employee &employee = registry_.getEmployee(ident);
    if (employee.tasks > 0) {
        fail("BUSY");
    }
    Record record;
    record.op = "DEL_EMP";
    record.ident = employee.ident;
    record.name = employee.name;
    record.skill = employee.skill;
    record.capacity = employee.capacity;
    record.load = employee.load;
    record.tasks = employee.tasks;
    journal_.push(record);
    registry_.dropEmployee(ident);
    return {"OK REMOVE emp=" + ident};
}

vector<string> Operations::removeTask(const string &ident) {
    Task &task = registry_.getTask(ident);
    if (isActive(task)) {
        fail("BUSY");
    }
    Record record;
    record.op = "DEL_TASK";
    record.ident = task.ident;
    record.title = task.title;
    record.skill = task.skill;
    record.effort = task.effort;
    record.priority = task.priority;
    record.owner = task.owner;
    record.progress = task.progress;
    record.status = statusName(task.status);
    journal_.push(record);
    const string owner = task.owner;
    registry_.dropTask(ident);
    if (!owner.empty()) {
        Employee &employee = registry_.getEmployee(owner);
        if (employee.tasks > 0) {
            employee.tasks -= 1;
        }
    }
    return {"OK REMOVE task=" + ident};
}

}  // namespace engine
