#include "common.hpp"

using namespace std;
using namespace engine;

i64 met::utilizationBp(i64 actual, i64 budget) {
    if (budget <= 0) {
        return 0;
    }
    return (actual * 10000) / budget;
}

i64 met::medianValue(const vector<i64>& values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 met::percentile90(const vector<i64>& values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t index = (9 * (ordered.size() - 1)) / 10;
    return ordered[index];
}

string met::errorTag(Status status) {
    switch (status) {
        case Status::Syntax: return "SYNTAX";
        case Status::Duplicate: return "DUPLICATE";
        case Status::NotFound: return "NOT_FOUND";
        case Status::State: return "STATE";
        case Status::Range: return "RANGE";
        case Status::Unknown: return "UNKNOWN";
        case Status::Empty: return "EMPTY";
        case Status::Ok: break;
    }
    return "INTERNAL";
}

string met::reportLine(const Task& task) {
    i64 util = utilizationBp(task.actual, task.budget);
    int alert = dom::isAlerting(task) ? 1 : 0;
    return "REPORT " + task.id + " " + task.name + " " + task.category +
           " " + to_string(task.budget) + " " + to_string(task.actual) +
           " " + to_string(util) + " " + to_string(task.sessions) +
           " " + to_string(task.alertAt) + " " + dom::statusOf(task) + " " +
           to_string(alert);
}

string met::summaryLine(const vector<Task>& tasks) {
    int count = static_cast<int>(tasks.size());
    i64 totalActual = 0;
    i64 totalBudget = 0;
    int alerts = 0;
    vector<i64> values;
    for (const Task& task : tasks) {
        totalActual += task.actual;
        totalBudget += task.budget;
        values.push_back(task.actual);
        if (dom::isAlerting(task)) {
            ++alerts;
        }
    }
    i64 average = count == 0 ? 0 : totalActual / count;
    return "SUMMARY " + to_string(count) + " " + to_string(totalActual) +
           " " + to_string(totalBudget) + " " + to_string(average) + " " +
           to_string(medianValue(values)) + " " +
           to_string(percentile90(values)) + " " + to_string(alerts);
}

string met::rankLine(int position, const Task& task) {
    i64 util = utilizationBp(task.actual, task.budget);
    int alert = dom::isAlerting(task) ? 1 : 0;
    return "RANK " + to_string(position) + " " + task.id + " " +
           to_string(task.actual) + " " + to_string(util) + " " +
           to_string(task.sessions) + " " + to_string(alert);
}

string met::leaderboardHeader(const string& selector, int shown) {
    return "LEADERBOARD " + selector + " " + to_string(shown);
}
