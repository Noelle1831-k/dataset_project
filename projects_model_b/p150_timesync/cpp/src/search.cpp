#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool rangeInt(const string &raw, int low, int high, int &out) {
    i64 value = 0;
    if (!Lexer::parseInteger(raw, value) || value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

} // namespace

bool Search::parseFilters(const vector<string> &args, SearchSpec &spec) {
    for (const string &field : args) {
        string key, raw;
        if (!Lexer::splitPair(field, key, raw)) {
            return false;
        }
        if (key == "status") {
            if (!parseStatus(raw, spec.status)) return false;
            spec.hasStatus = true;
        } else if (key == "priority") {
            if (!rangeInt(raw, 1, 5, spec.priority)) return false;
            spec.hasPriority = true;
        } else if (key == "min_priority") {
            if (!rangeInt(raw, 1, 5, spec.minPriority)) return false;
            spec.hasMinPriority = true;
        } else if (key == "max_priority") {
            if (!rangeInt(raw, 1, 5, spec.maxPriority)) return false;
            spec.hasMaxPriority = true;
        } else if (key == "min_score") {
            if (!rangeInt(raw, 0, 1000, spec.minScore)) return false;
            spec.hasMinScore = true;
        } else if (key == "max_score") {
            if (!rangeInt(raw, 0, 1000, spec.maxScore)) return false;
            spec.hasMaxScore = true;
        } else if (key == "start_from") {
            if (!rangeInt(raw, 0, DAY_MINUTES, spec.startFrom)) return false;
            spec.hasStartFrom = true;
        } else if (key == "start_to") {
            if (!rangeInt(raw, 0, DAY_MINUTES, spec.startTo)) return false;
            spec.hasStartTo = true;
        } else if (key == "title") {
            if (!Lexer::validTitle(raw)) return false;
            spec.title = raw;
            spec.hasTitle = true;
        } else {
            return false;
        }
    }
    return true;
}

bool Search::matches(const Task &task, const SearchSpec &spec) {
    i64 score = scoreOf(task);
    if (spec.hasStatus && task.status != spec.status) return false;
    if (spec.hasPriority && task.priority != spec.priority) return false;
    if (spec.hasMinPriority && task.priority < spec.minPriority) return false;
    if (spec.hasMaxPriority && task.priority > spec.maxPriority) return false;
    if (spec.hasMinScore && score < spec.minScore) return false;
    if (spec.hasMaxScore && score > spec.maxScore) return false;
    if (spec.hasStartFrom && task.start < spec.startFrom) return false;
    if (spec.hasStartTo && task.start > spec.startTo) return false;
    if (spec.hasTitle && task.title != spec.title) return false;
    return true;
}

vector<Task> Search::filtered(const vector<Task> &tasks, const SearchSpec &spec) {
    vector<Task> chosen;
    for (const Task &task : tasks) {
        if (matches(task, spec)) {
            chosen.push_back(task);
        }
    }
    sort(chosen.begin(), chosen.end(), [](const Task &left, const Task &right) {
        if (left.start != right.start) return left.start < right.start;
        return left.id < right.id;
    });
    return chosen;
}

vector<Task> Search::leaderboard(vector<Task> tasks, int limit) {
    sort(tasks.begin(), tasks.end(), [](const Task &left, const Task &right) {
        i64 leftScore = scoreOf(left);
        i64 rightScore = scoreOf(right);
        if (leftScore != rightScore) return leftScore > rightScore;
        if (left.priority != right.priority) return left.priority > right.priority;
        if (left.start != right.start) return left.start < right.start;
        return left.id < right.id;
    });
    size_t keep = min(static_cast<size_t>(limit), tasks.size());
    tasks.resize(keep);
    return tasks;
}
