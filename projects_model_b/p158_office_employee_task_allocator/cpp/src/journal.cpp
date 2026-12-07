#include "common.hpp"

namespace engine {
using namespace std;

Journal::Journal(Registry &registry) : registry_(registry) {}

void Journal::push(const Record &record) { records_.push_back(record); }

size_t Journal::depth() const { return records_.size(); }

i64 Journal::rollback(i64 count) {
    i64 undone = 0;
    while (undone < count && !records_.empty()) {
        const Record record = records_.back();
        records_.pop_back();
        replay(record);
        undone += 1;
    }
    return undone;
}

void Journal::replay(const Record &record) {
    if (record.op == "ADD_EMP") {
        registry_.dropEmployee(record.ident);
        return;
    }
    if (record.op == "ADD_TASK") {
        registry_.dropTask(record.ident);
        return;
    }
    if (record.op == "BIND") {
        Task &task = registry_.getTask(record.task);
        Employee &employee = registry_.getEmployee(record.emp);
        task.progress = record.progress;
        release(employee, task);
        return;
    }
    if (record.op == "PROGRESS") {
        Task &task = registry_.getTask(record.task);
        if (record.freed != 0 && !record.emp.empty()) {
            Employee &employee = registry_.getEmployee(record.emp);
            employee.load += record.freed;
        }
        task.progress = record.progress;
        task.status = statusFromName(record.status);
        return;
    }
    if (record.op == "DEL_EMP") {
        Employee employee =
            makeEmployee(record.ident, record.name, record.skill, record.capacity);
        employee.load = record.load;
        employee.tasks = record.tasks;
        registry_.restoreEmployee(employee);
        return;
    }
    if (record.op == "DEL_TASK") {
        Task task = makeTask(record.ident, record.title, record.skill, record.effort,
                             record.priority);
        task.owner = record.owner;
        task.progress = record.progress;
        task.status = statusFromName(record.status);
        registry_.restoreTask(task);
        if (!task.owner.empty() && task.status == TaskStatus::Complete) {
            Employee &owner = registry_.getEmployee(task.owner);
            owner.tasks += 1;
        }
    }
}

}  // namespace engine
