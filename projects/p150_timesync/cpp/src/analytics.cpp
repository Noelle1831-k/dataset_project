// Integer aggregate statistics and report line formatting.

#include "app.hpp"

using namespace std;

namespace ts {

int median_minutes(vector<int> durations) {
    if (durations.empty()) {
        return 0;
    }
    sort(durations.begin(), durations.end());
    int size = (int)durations.size();
    int mid = size / 2;
    if (size % 2 == 1) {
        return durations[mid];
    }
    return (durations[mid - 1] + durations[mid]) / 2;
}

int conflicted_tasks(Store &st) {
    int count = 0;
    for (int i = 0; i < (int)st.tasks.size(); i += 1) {
        const Task &task = st.tasks[i];
        if (st.overlaps(task.start, task.dur, task.tid)) {
            count += 1;
        }
    }
    return count;
}

string stats_report(Store &st) {
    int count = st.count();
    vector<int> durations;
    int total = 0;
    for (int i = 0; i < (int)st.tasks.size(); i += 1) {
        durations.push_back(st.tasks[i].dur);
        total += st.tasks[i].dur;
    }
    int mean = 0;
    if (count > 0) {
        mean = total / count;
    }
    int median = median_minutes(durations);
    int util = total * 10000 / DAY_MIN;
    int hist[6] = {0, 0, 0, 0, 0, 0};
    for (int i = 0; i < (int)st.tasks.size(); i += 1) {
        hist[st.tasks[i].prio] += 1;
    }
    string out = "STATS " + to_string(count) + " " + to_string(total) + " " + to_string(mean) + " " +
                 to_string(median) + " " + to_string(util) + " " + to_string(conflicted_tasks(st)) + " " +
                 to_string(st.free_minutes());
    for (int i = 0; i < 6; i += 1) {
        out += " " + to_string(hist[i]);
    }
    return out;
}

}
