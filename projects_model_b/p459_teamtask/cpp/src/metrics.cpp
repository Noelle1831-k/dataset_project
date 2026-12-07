#include "common.hpp"
#include <sstream>
using namespace std;
using namespace engine;

Summary engine::metDashboard(const vector<Task> &tasks, const string &owner) {
    Summary summary;
    summary.member = owner;
    vector<i64> values;
    for (const Task &task : tasks) {
        if (task.owner != owner) continue;
        summary.tasks += 1;
        summary.points += task.points;
        values.push_back(task.points);
        if (task.status == "DONE") {
            summary.done += 1;
            summary.donePoints += task.points;
        } else {
            summary.open += 1;
        }
    }
    sort(values.begin(), values.end());
    if (summary.tasks > 0) {
        summary.median = values[static_cast<size_t>((summary.tasks - 1) / 2)];
        i64 index = (9 * summary.tasks + 9) / 10 - 1;
        summary.p90 = values[static_cast<size_t>(index)];
        summary.completion = summary.done * 10000 / summary.tasks;
    }
    return summary;
}

string engine::metDashboardLine(const Summary &summary) {
    ostringstream output;
    output << "MEMBER " << summary.member << " TASKS " << summary.tasks
           << " OPEN " << summary.open << " DONE " << summary.done
           << " POINTS " << summary.points << " DONE_POINTS " << summary.donePoints
           << " COMPLETION " << summary.completion << " MEDIAN " << summary.median
           << " P90 " << summary.p90;
    return output.str();
}

string engine::metRankLine(i64 position, const RankRow &row) {
    ostringstream output;
    output << "RANK " << position << " " << row.owner << " DONE " << row.doneCount
           << " POINTS " << row.donePoints;
    return output.str();
}

string engine::metCountLine(i64 count) {
    return "COUNT " + to_string(count);
}
