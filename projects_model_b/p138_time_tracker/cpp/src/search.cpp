#include "common.hpp"

using namespace std;
using namespace engine;

vector<Task> srch::filterCategory(const vector<Task>& tasks,
                                  const string& selector) {
    if (selector == "ALL") {
        return tasks;
    }
    vector<Task> selected;
    for (const Task& task : tasks) {
        if (task.category == selector) {
            selected.push_back(task);
        }
    }
    return selected;
}

vector<Task> srch::rankTasks(const vector<Task>& tasks) {
    vector<Task> ranked = tasks;
    sort(ranked.begin(), ranked.end(), [](const Task& left, const Task& right) {
        if (left.actual != right.actual) {
            return left.actual > right.actual;
        }
        if (left.sessions != right.sessions) {
            return left.sessions > right.sessions;
        }
        return left.id < right.id;
    });
    return ranked;
}

vector<Task> srch::topTasks(const vector<Task>& tasks, int limit) {
    vector<Task> ranked = rankTasks(tasks);
    vector<Task> chosen;
    for (const Task& task : ranked) {
        if (static_cast<int>(chosen.size()) >= limit) {
            break;
        }
        chosen.push_back(task);
    }
    return chosen;
}

int srch::scanAlerts(const vector<Task>& tasks) {
    int total = 0;
    for (const Task& task : tasks) {
        if (task.actual >= task.alertAt) {
            ++total;
        }
    }
    return total;
}
