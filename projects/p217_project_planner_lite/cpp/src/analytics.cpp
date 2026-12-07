#include "app.hpp"

using namespace std;

static int median_effort(vector<int> efforts) {
    if (efforts.empty()) {
        return 0;
    }
    sort(efforts.begin(), efforts.end());
    size_t middle = efforts.size() / 2;
    if (efforts.size() % 2 == 1) {
        return efforts[middle];
    }
    return (efforts[middle - 1] + efforts[middle]) / 2;
}

vector<string> report_stats(Store &store) {
    int done = 0;
    int open_count = 0;
    int overdue = 0;
    long long effort_sum = 0;
    long long progress_sum = 0;
    long long priority_sum = 0;
    int on_time = 0;
    vector<int> efforts;
    for (map<int, Task>::iterator it = store.tasks.begin(); it != store.tasks.end(); ++it) {
        Task &task = it->second;
        string status = task.status(store.today);
        if (status == "DONE") {
            done += 1;
            if (task.done_day <= task.deadline) {
                on_time += 1;
            }
        } else if (status == "OPEN") {
            open_count += 1;
        } else {
            overdue += 1;
        }
        effort_sum += task.effort;
        progress_sum += task.progress;
        priority_sum += task.priority;
        efforts.push_back(task.effort);
    }
    long long completion = 0;
    if (store.count() != 0 && effort_sum != 0) {
        completion = (progress_sum * 10000) / effort_sum;
    }
    int med = median_effort(efforts);
    long long score = (long long)done * 500 + (long long)on_time * 300 +
        priority_sum * 10 - (long long)overdue * 200;
    return {"STATS " + to_string(store.count()) + " " + to_string(open_count) + " " +
        to_string(done) + " " + to_string(overdue) + " " + to_string(effort_sum) + " " +
        to_string(progress_sum) + " " + to_string(completion) + " " +
        to_string(med) + " " + to_string(score)};
}
