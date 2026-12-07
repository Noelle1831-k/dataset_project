#include "app.hpp"

#include <algorithm>

using namespace std;

int scoreOf(const Task &task) {
    int capped = task.dur;
    if (capped > 600) {
        capped = 600;
    }
    return task.prio * 1000 + (100 - task.progress) * 3 + (600 - capped);
}

static bool rankLess(const Task &left, const Task &right) {
    int leftScore = scoreOf(left);
    int rightScore = scoreOf(right);
    if (leftScore != rightScore) {
        return leftScore > rightScore;
    }
    return left.id < right.id;
}

vector<Task> rankTasks(const Store &store, int limit) {
    vector<Task> candidates;
    for (size_t i = 0; i < store.tasks.size(); i += 1) {
        if (statusOf(store.tasks[i]) == "open") {
            candidates.push_back(store.tasks[i]);
        }
    }
    sort(candidates.begin(), candidates.end(), rankLess);
    vector<Task> ordered;
    for (size_t i = 0; i < candidates.size(); i += 1) {
        if (static_cast<int>(i) >= limit) {
            break;
        }
        ordered.push_back(candidates[i]);
    }
    return ordered;
}

static bool planLess(const Task &left, const Task &right) {
    if (left.start != right.start) {
        return left.start < right.start;
    }
    if (left.dur != right.dur) {
        return left.dur < right.dur;
    }
    return left.id < right.id;
}

vector<PlanEntry> planSlots(const Store &store) {
    vector<Task> candidates;
    for (size_t i = 0; i < store.tasks.size(); i += 1) {
        if (statusOf(store.tasks[i]) == "open") {
            candidates.push_back(store.tasks[i]);
        }
    }
    sort(candidates.begin(), candidates.end(), planLess);
    vector<PlanEntry> plan;
    int cursor = 0;
    for (size_t i = 0; i < candidates.size(); i += 1) {
        int effective = candidates[i].start;
        if (effective < cursor) {
            effective = cursor;
        }
        cursor = effective + candidates[i].dur;
        PlanEntry entry;
        entry.id = candidates[i].id;
        entry.effStart = effective;
        entry.effEnd = cursor;
        entry.slack = effective - candidates[i].start;
        plan.push_back(entry);
    }
    return plan;
}
