#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::basisPoints(i64 numerator, i64 denominator) {
    if (denominator <= 0) {
        return 0;
    }
    return numerator * 10000 / denominator;
}

size_t engine::percentileIndex(size_t total, int percent) {
    if (total == 0) {
        return 0;
    }
    const size_t index =
        static_cast<size_t>((percent * static_cast<int>(total) + 99) / 100) - 1;
    return min(total - 1, index);
}

namespace {
struct ReportValues {
    i64 count = 0;
    i64 planned = 0;
    i64 done = 0;
    i64 skipped = 0;
    i64 minutes = 0;
    i64 average = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 completion = 0;
    i64 load = 0;
};

ReportValues computeMetrics(const vector<Task> &tasks, i64 low, i64 high) {
    ReportValues values;
    vector<Task> selected;
    for (const Task &task : tasks) {
        if (low <= task.start && task.start <= high) {
            selected.push_back(task);
        }
    }
    values.count = static_cast<i64>(selected.size());
    i64 totalPriority = 0;
    vector<int> durations;
    for (const Task &task : selected) {
        if (task.status == TaskState::Done) {
            values.done += 1;
        } else if (task.status == TaskState::Skipped) {
            values.skipped += 1;
        } else {
            values.planned += 1;
            values.minutes += task.duration;
        }
        totalPriority += task.priority;
        durations.push_back(task.duration);
    }
    sort(durations.begin(), durations.end());
    if (values.count > 0) {
        values.median = durations[static_cast<size_t>((values.count - 1) / 2)];
        values.p90 = durations[percentileIndex(
            static_cast<size_t>(values.count), 90)];
    }
    values.average = basisPoints(totalPriority, values.count);
    values.completion = basisPoints(values.done, values.done + values.skipped);
    values.load = basisPoints(values.minutes, high - low + 1);
    if (values.load > 10000) {
        values.load = 10000;
    }
    return values;
}

struct Window {
    bool good = true;
    i64 value = 0;
    string error;
};

Window windowValue(const Pairs &pairs, const string &key, i64 fallback) {
    const string *text = pairs.find(key);
    if (text == nullptr) {
        return {true, fallback, ""};
    }
    i64 value = 0;
    if (!parseUint(*text, value)) {
        return {false, 0, "FORMAT"};
    }
    if (value < 0 || value > MAX_START) {
        return {false, 0, "RANGE"};
    }
    return {true, value, ""};
}
}  // namespace

vector<string> engine::runReport(const vector<Task> &tasks,
                                 const Pairs &pairs) {
    for (const auto &item : pairs.items) {
        if (item.first != "from" && item.first != "to") {
            return {"ERR ARG"};
        }
    }
    const Window low = windowValue(pairs, "from", 0);
    if (!low.good) {
        return {"ERR " + low.error};
    }
    const Window high = windowValue(pairs, "to", MAX_START);
    if (!high.good) {
        return {"ERR " + high.error};
    }
    if (low.value > high.value) {
        return {"ERR RANGE"};
    }
    const ReportValues values =
        computeMetrics(tasks, low.value, high.value);
    return {"REPORT count=" + to_string(values.count) +
            " planned=" + to_string(values.planned) +
            " done=" + to_string(values.done) +
            " skipped=" + to_string(values.skipped) +
            " minutes=" + to_string(values.minutes) +
            " avg_priority_bps=" + to_string(values.average) +
            " median_duration=" + to_string(values.median) +
            " p90_duration=" + to_string(values.p90) +
            " completion_bps=" + to_string(values.completion) +
            " load_bps=" + to_string(values.load)};
}
