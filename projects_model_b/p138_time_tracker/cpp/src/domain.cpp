#include "common.hpp"

using namespace std;
using namespace engine;

Task dom::makeTask(const string& id, const string& name,
                   const string& category, i64 budget, i64 alertAt) {
    Task task;
    task.id = id;
    task.name = name;
    task.category = category;
    task.budget = budget;
    task.alertAt = alertAt;
    task.actual = 0;
    task.sessions = 0;
    task.running = false;
    task.started = -1;
    return task;
}

bool dom::validRegistration(const string& id, const string& name,
                            const string& category, i64 budget, i64 alertAt) {
    if (!lex::validId(id) || !lex::validName(name) ||
        !lex::validCategory(category)) {
        return false;
    }
    if (budget < 1 || budget > lex::kMaxBudget) {
        return false;
    }
    return alertAt >= 0 && alertAt <= budget;
}

bool dom::isAlerting(const Task& task) {
    return task.actual >= task.alertAt;
}

const char* dom::statusOf(const Task& task) {
    if (task.running) {
        return "RUNNING";
    }
    if (isAlerting(task)) {
        return "ALERT";
    }
    return "READY";
}
