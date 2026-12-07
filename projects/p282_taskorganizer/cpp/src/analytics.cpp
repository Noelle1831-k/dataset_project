#include "app.hpp"

#include <algorithm>

using namespace std;

int medianValue(vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    return values[values.size() / 2];
}

string bestTaskId(const Store &store) {
    vector<Task> ordered = sortedTasks(store);
    if (ordered.empty()) {
        return "-";
    }
    int bestIndex = 0;
    for (size_t i = 1; i < ordered.size(); i += 1) {
        if (scoreOf(ordered[i]) > scoreOf(ordered[bestIndex])) {
            bestIndex = static_cast<int>(i);
        }
    }
    return ordered[static_cast<size_t>(bestIndex)].id;
}

vector<string> statsLines(const Store &store) {
    int total = static_cast<int>(store.tasks.size());
    int openCount = 0;
    int doneCount = 0;
    int durationSum = 0;
    vector<int> durations;
    for (size_t i = 0; i < store.tasks.size(); i += 1) {
        const Task &task = store.tasks[i];
        durations.push_back(task.dur);
        durationSum += task.dur;
        if (statusOf(task) == "done") {
            doneCount += 1;
        } else {
            openCount += 1;
        }
    }
    int average = total > 0 ? durationSum / total : 0;
    vector<string> lines;
    lines.push_back("total " + to_string(total));
    lines.push_back("open " + to_string(openCount));
    lines.push_back("done " + to_string(doneCount));
    lines.push_back("dur " + to_string(durationSum));
    lines.push_back("avg " + to_string(average));
    lines.push_back("median " + to_string(medianValue(durations)));
    lines.push_back("top " + bestTaskId(store));
    return lines;
}
