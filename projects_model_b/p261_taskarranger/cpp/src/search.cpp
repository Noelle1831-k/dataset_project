#include "common.hpp"
using namespace std;
using namespace engine;

FilterSpec engine::readFilter(const Fields &fields) {
    FilterSpec spec;
    auto category = fields.find("category");
    if (category != fields.end()) {
        spec.hasCategory = true;
        spec.category = parseCategory(category->second);
    }
    auto status = fields.find("status");
    if (status != fields.end()) {
        spec.hasStatus = true;
        spec.status = parseStatus(status->second);
    }
    auto minprio = fields.find("minprio");
    if (minprio != fields.end()) {
        spec.hasMinPriority = true;
        spec.minPriority = parseInt(minprio->second, 0, 100);
    }
    return spec;
}

vector<Task *> engine::selectTasks(const vector<Task *> &tasks, const FilterSpec &spec) {
    vector<Task *> selected;
    for (Task *task : tasks) {
        if (spec.hasCategory && task->category != spec.category) {
            continue;
        }
        if (spec.hasStatus && task->status != spec.status) {
            continue;
        }
        if (spec.hasMinPriority && task->priority < spec.minPriority) {
            continue;
        }
        selected.push_back(task);
    }
    sort(selected.begin(), selected.end(), [](Task *left, Task *right) {
        if (left->priority != right->priority) {
            return left->priority > right->priority;
        }
        if (left->deadline != right->deadline) {
            return left->deadline < right->deadline;
        }
        return left->id < right->id;
    });
    return selected;
}

string engine::renderTask(const Task &task) {
    return "TASK id=" + to_string(task.id) + " title=" + task.title +
           " cat=" + task.category + " priority=" + to_string(task.priority) +
           " duration=" + to_string(task.duration) +
           " deadline=" + to_string(task.deadline) +
           " status=" + task.status + " start=" + to_string(task.start);
}

vector<string> engine::filterLines(const vector<Task *> &tasks, const Fields &fields) {
    FilterSpec spec = readFilter(fields);
    vector<Task *> selected = selectTasks(tasks, spec);
    vector<string> lines;
    lines.push_back("COUNT " + to_string(selected.size()));
    for (Task *task : selected) {
        lines.push_back(renderTask(*task));
    }
    return lines;
}
