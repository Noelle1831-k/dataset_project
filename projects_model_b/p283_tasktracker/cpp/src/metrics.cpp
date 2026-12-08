#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

string render_task(const Task &task) {
    ostringstream line;
    line << "TASK id=" << task.id << " title=" << task.title
         << " priority=" << task.priority << " duration=" << task.duration
         << " start=" << task.start << " end=" << task_end(task)
         << " progress=" << task.progress << " status=" << task_status(task);
    return line.str();
}

string render_rank(i64 position, const Task &task) {
    ostringstream line;
    line << "RANK rank=" << position << " id=" << task.id
         << " score=" << task_score(task) << " progress=" << task.progress
         << " status=" << task_status(task);
    return line.str();
}

string render_report(const vector<Task> &tasks) {
    const i64 count = static_cast<i64>(tasks.size());
    i64 pending = 0;
    i64 active = 0;
    i64 done = 0;
    i64 total_minutes = 0;
    i64 progress_total = 0;
    i64 avg_progress = 0;
    i64 median_duration = 0;
    i64 p90_start = 0;
    i64 outliers = 0;
    i64 utilization_bps = 0;
    if (count > 0) {
        vector<i64> durations;
        vector<i64> starts;
        for (const Task &task : tasks) {
            const string status = task_status(task);
            if (status == "PENDING") ++pending;
            if (status == "ACTIVE") ++active;
            if (status == "DONE") ++done;
            total_minutes += task.duration;
            progress_total += task.progress;
            durations.push_back(task.duration);
            starts.push_back(task.start);
        }
        avg_progress = progress_total / count;
        sort(durations.begin(), durations.end());
        median_duration = durations[static_cast<size_t>((count - 1) / 2)];
        sort(starts.begin(), starts.end());
        i64 p90_index = (9 * count + 9) / 10 - 1;
        if (p90_index < 0) p90_index = 0;
        p90_start = starts[static_cast<size_t>(p90_index)];
        const i64 mean_duration = total_minutes / count;
        for (const Task &task : tasks) {
            if (task.duration > 2 * mean_duration) ++outliers;
        }
        utilization_bps = total_minutes * 10000 / MAX_MINUTE;
    }
    ostringstream line;
    line << "OK REPORT tasks=" << count << " pending=" << pending
         << " active=" << active << " done=" << done
         << " total_minutes=" << total_minutes
         << " avg_progress=" << avg_progress
         << " median_duration=" << median_duration
         << " p90_start=" << p90_start << " outliers=" << outliers
         << " utilization_bps=" << utilization_bps;
    return line.str();
}

}  // namespace engine
