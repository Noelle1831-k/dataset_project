#include "common.hpp"
using namespace std;
using namespace engine;

bool srchMatches(const Task &task, const string &status, i64 minPriority) {
    if (status != "ANY" && task.status != status) return false;
    return task.priority >= minPriority;
}

vector<Task> engine::srchFilter(vector<Task> tasks, const string &status, i64 minPriority) {
    vector<Task> selected;
    for (const Task &task : tasks) {
        if (srchMatches(task, status, minPriority)) selected.push_back(task);
    }
    sort(selected.begin(), selected.end(), [](const Task &left, const Task &right) {
        if (left.priority != right.priority) return left.priority > right.priority;
        if (left.due != right.due) return left.due < right.due;
        return left.taskId < right.taskId;
    });
    return selected;
}

vector<RankRow> engine::srchLeaderboard(const vector<Task> &tasks, i64 limit) {
    set<string> names;
    for (const Task &task : tasks) names.insert(task.owner);
    vector<RankRow> rows;
    for (const string &owner : names) {
        RankRow row;
        row.owner = owner;
        for (const Task &task : tasks) {
            if (task.owner == owner && task.status == "DONE") {
                row.doneCount += 1;
                row.donePoints += task.points;
            }
        }
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), [](const RankRow &left, const RankRow &right) {
        if (left.donePoints != right.donePoints) return left.donePoints > right.donePoints;
        if (left.doneCount != right.doneCount) return left.doneCount > right.doneCount;
        return left.owner < right.owner;
    });
    if (static_cast<i64>(rows.size()) > limit) rows.resize(static_cast<size_t>(limit));
    return rows;
}
