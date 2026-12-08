#include "common.hpp"

using namespace std;
using namespace engine;

string engine::render_task(const Task &task) {
    string slot = task.slot_start < 0 ? "NONE" :
        to_string(task.slot_start) + "-" + to_string(slot_end(task));
    ostringstream out;
    out << "TASK id=" << task.id << " title=" << task.title
        << " priority=" << task.priority << " duration=" << task.duration
        << " category=" << task.category << " status=" << task.status
        << " slot=" << slot << " slack=" << task_slack(task);
    return out.str();
}

string engine::render_rank(int position, const Task &task, const string &metric, int value) {
    ostringstream out;
    out << "RANK pos=" << position << " id=" << task.id << " title=" << task.title
        << " metric=" << metric << " value=" << value;
    return out.str();
}

static int percentile(const vector<int> &values, int numerator, int denominator) {
    int size = static_cast<int>(values.size());
    int rank = max(1, (numerator * size + denominator - 1) / denominator);
    return values[static_cast<size_t>(min(size - 1, rank - 1))];
}

string engine::report_line(const vector<Task> &tasks) {
    int total = static_cast<int>(tasks.size());
    int active = 0, priority_sum = 0;
    vector<int> durations;
    vector<int> starts;
    for (const Task &task : tasks) {
        priority_sum += task.priority;
        durations.push_back(task.duration);
        if (task.status == "ACTIVE") {
            ++active;
            if (task.slot_start >= 0) starts.push_back(task.slot_start);
        }
    }
    int occupied = 0;
    for (const Task &task : tasks) if (task.status == "ACTIVE") occupied += task.duration;
    int util_bp = occupied * 10000 / 1440;
    int avg_bp = total ? priority_sum * 2000 / total : 0;
    sort(durations.begin(), durations.end());
    int median = total ? durations[static_cast<size_t>((total - 1) / 2)] : 0;
    int p90 = total ? percentile(durations, 9, 10) : 0;
    string earliest = "NONE", latest = "NONE";
    if (!starts.empty()) {
        auto bounds = minmax_element(starts.begin(), starts.end());
        earliest = to_string(bounds.first[0]);
        latest = to_string(bounds.second[0]);
    }
    ostringstream out;
    out << "REPORT total=" << total << " active=" << active << " done=" << total - active
        << " util_bp=" << util_bp << " avg_priority_bp=" << avg_bp
        << " median_duration=" << median << " p90_duration=" << p90
        << " earliest=" << earliest << " latest=" << latest;
    return out.str();
}
