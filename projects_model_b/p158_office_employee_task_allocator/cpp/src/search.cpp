#include "common.hpp"

namespace engine {
using namespace std;

namespace {

int comparePrimary(const Task &left, const Task &right, const string &sortKey) {
    i64 leftValue = 0;
    i64 rightValue = 0;
    bool numeric = true;
    if (sortKey == "SKILL") {
        leftValue = left.skill;
        rightValue = right.skill;
    } else if (sortKey == "EFFORT") {
        leftValue = left.effort;
        rightValue = right.effort;
    } else if (sortKey == "PRIORITY") {
        leftValue = left.priority;
        rightValue = right.priority;
    } else if (sortKey == "PROGRESS") {
        leftValue = left.progress;
        rightValue = right.progress;
    } else {
        numeric = false;
    }
    if (numeric) {
        if (leftValue < rightValue) {
            return -1;
        }
        return leftValue > rightValue ? 1 : 0;
    }
    const string leftText = sortKey == "EMP" ? (left.owner.empty() ? "~" : left.owner)
                                             : (sortKey == "NAME" ? left.title : left.ident);
    const string rightText = sortKey == "EMP" ? (right.owner.empty() ? "~" : right.owner)
                                              : (sortKey == "NAME" ? right.title : right.ident);
    if (leftText < rightText) {
        return -1;
    }
    return leftText > rightText ? 1 : 0;
}

string renderRow(const Task &task) {
    return "ROW task=" + task.ident + " emp=" +
           (task.owner.empty() ? string("-") : task.owner) +
           " status=" + statusName(task.status) + " progress=" +
           to_string(task.progress) + " skill=" + to_string(task.skill) +
           " effort=" + to_string(task.effort) + " priority=" +
           to_string(task.priority);
}

}  // namespace

vector<string> filterTasks(const Fields &fields, Registry &registry) {
    checkKeys(fields, {"status", "sort", "order", "limit"});
    const vector<string> statuses = {"OPEN", "ACTIVE", "COMPLETE", "ALL"};
    const vector<string> sorts = {"TASK", "SKILL", "EFFORT", "PRIORITY",
                                  "PROGRESS", "EMP", "NAME"};
    const vector<string> orders = {"ASC", "DESC"};
    const string status = optionalEnum(fields, "status", statuses, "ALL");
    const string sort = optionalEnum(fields, "sort", sorts, "TASK");
    const string order = optionalEnum(fields, "order", orders, "ASC");
    const i64 limit = optionalInt(fields, "limit", 0, 200, 200);
    vector<Task *> rows = registry.orderedTasks();
    rows.erase(remove_if(rows.begin(), rows.end(),
                         [&status](const Task *task) {
                             return status != "ALL" && statusName(task->status) != status;
                         }),
               rows.end());
    stable_sort(rows.begin(), rows.end(),
                [](const Task *left, const Task *right) {
                    return left->ident < right->ident;
                });
    if (order == "DESC") {
        stable_sort(rows.begin(), rows.end(), [&sort](const Task *left, const Task *right) {
            return comparePrimary(*left, *right, sort) > 0;
        });
    } else {
        stable_sort(rows.begin(), rows.end(), [&sort](const Task *left, const Task *right) {
            return comparePrimary(*left, *right, sort) < 0;
        });
    }
    vector<string> lines;
    const i64 available = static_cast<i64>(rows.size());
    const i64 take = limit < available ? limit : available;
    for (i64 index = 0; index < take; ++index) {
        lines.push_back(renderRow(*rows[static_cast<size_t>(index)]));
    }
    lines.push_back("FILTER count=" + to_string(take));
    return lines;
}

}  // namespace engine
