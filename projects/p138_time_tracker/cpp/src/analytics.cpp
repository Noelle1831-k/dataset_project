#include "app.hpp"

using namespace std;

static long long medianOf(vector<long long> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t size = values.size();
    if (size % 2 == 1) {
        return values[size / 2];
    }
    long long low = values[size / 2 - 1];
    long long high = values[size / 2];
    return (low + high) / 2;
}

static int countOver(Store &store) {
    int total = 0;
    vector<Task *> tasks = storeOrdered(store);
    for (size_t index = 0; index < tasks.size(); index += 1) {
        if (tasks[index]->budget > 0 && usageBps(*tasks[index]) >= 10000) {
            total += 1;
        }
    }
    return total;
}

static int countAlerts(Store &store) {
    int total = 0;
    vector<Task *> tasks = storeOrdered(store);
    for (size_t index = 0; index < tasks.size(); index += 1) {
        Task *task = tasks[index];
        for (size_t slot = 0; slot < task->alarms.size(); slot += 1) {
            if (task->alarms[slot] <= task->elapsed) {
                total += 1;
            }
        }
    }
    return total;
}

Result runStats(Store &store, const vector<string> &args) {
    if (!args.empty()) {
        return errResult("ERR ARGS");
    }
    vector<Task *> tasks = storeOrdered(store);
    vector<long long> values;
    long long total = 0;
    long long running = 0;
    for (size_t index = 0; index < tasks.size(); index += 1) {
        Task *task = tasks[index];
        total += task->elapsed;
        values.push_back(task->elapsed);
        if (task->since >= 0) {
            running += 1;
        }
    }
    long long count = static_cast<long long>(tasks.size());
    long long mean = count > 0 ? total / count : 0;
    long long median = medianOf(values);
    long long peak = values.empty() ? 0 : *max_element(values.begin(), values.end());
    string line = "STATS n=" + to_string(count) + " total=" + to_string(total) +
                  " mean=" + to_string(mean) + " median=" + to_string(median) +
                  " max=" + to_string(peak) + " running=" + to_string(running) +
                  " over=" + to_string(countOver(store)) +
                  " alerts=" + to_string(countAlerts(store));
    return okResult(line);
}
