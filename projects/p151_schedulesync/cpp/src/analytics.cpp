#include "app.hpp"

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

using namespace std;

namespace {
long long mergedBusy(const vector<Task> &rows, long long begin, long long end) {
    vector<pair<long long, long long>> spans;
    for (const Task &task : rows) {
        long long left = max(begin, static_cast<long long>(task.start));
        long long right = min(end, static_cast<long long>(task.finish()));
        if (left < right) {
            spans.push_back(make_pair(left, right));
        }
    }
    sort(spans.begin(), spans.end());
    long long total = 0;
    long long cursor = 0;
    for (size_t index = 0; index < spans.size(); index += 1) {
        long long left = spans[index].first;
        long long right = spans[index].second;
        if (index == 0 || left > cursor) {
            total += right - left;
            cursor = right;
        } else if (right > cursor) {
            total += right - cursor;
            cursor = right;
        }
    }
    return total;
}

long long conflictPairs(const vector<Task> &rows, long long begin,
                        long long end) {
    long long pairs = 0;
    for (size_t first = 0; first < rows.size(); first += 1) {
        for (size_t second = first + 1; second < rows.size(); second += 1) {
            long long left = max(begin, static_cast<long long>(rows[first].start));
            left = max(left, static_cast<long long>(rows[second].start));
            long long right = min(end, static_cast<long long>(rows[first].finish()));
            right = min(right, static_cast<long long>(rows[second].finish()));
            if (left < right) {
                pairs += 1;
            }
        }
    }
    return pairs;
}
}

string buildReport(Store &store, long long begin, long long end) {
    vector<Task> rows = selectTasks(store, begin, end, 0, false);
    long long count = static_cast<long long>(rows.size());
    long long width = end - begin;
    long long busy = mergedBusy(rows, begin, end);
    long long util = width > 0 ? (busy * 10000) / width : 0;
    long long conflicts = conflictPairs(rows, begin, end);
    vector<int> durations;
    for (const Task &task : rows) {
        durations.push_back(task.duration);
    }
    sort(durations.begin(), durations.end());
    long long average = 0;
    long long median = 0;
    if (count > 0) {
        long long sum = 0;
        for (int value : durations) {
            sum += value;
        }
        average = sum / count;
        median = durations[static_cast<size_t>((count - 1) / 2)];
    }
    return "REPORT " + to_string(count) + " " + to_string(busy) + " " +
           to_string(util) + " " + to_string(conflicts) + " " +
           to_string(average) + " " + to_string(median);
}
