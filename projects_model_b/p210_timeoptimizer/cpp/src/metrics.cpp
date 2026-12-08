#include "common.hpp"

namespace engine {

using namespace std;

Stats met_stats(const vector<Task> &tasks) {
    Stats stats;
    int n = static_cast<int>(tasks.size());
    if (n == 0) return stats;
    vector<i64> values;
    for (const Task &task : tasks) values.push_back(task.dur);
    sort(values.begin(), values.end());
    for (i64 value : values) stats.total += value;
    stats.avg = stats.total / n;
    if (n % 2 == 1) stats.median = values[n / 2];
    else stats.median = (values[n / 2 - 1] + values[n / 2]) / 2;
    int rank = (9 * n + 9) / 10;
    stats.p90 = values[rank - 1];
    return stats;
}

string met_format_plan(const Plan &plan) {
    ostringstream out;
    out << "PLAN count=" << plan.count << " makespan=" << plan.makespan
        << " late=" << plan.late << " total_late=" << plan.total_late << " order=";
    if (plan.order.empty()) out << "-";
    else {
        for (size_t i = 0; i < plan.order.size(); ++i) {
            if (i > 0) out << ",";
            out << plan.order[i];
        }
    }
    return out.str();
}

string met_format_filter(const vector<string> &ids) {
    ostringstream out;
    out << "FILTER count=" << ids.size() << " ids=";
    if (ids.empty()) out << "-";
    else {
        for (size_t i = 0; i < ids.size(); ++i) {
            if (i > 0) out << ",";
            out << ids[i];
        }
    }
    return out.str();
}

string met_report(const vector<Task> &tasks, const Plan &plan, int version) {
    Stats stats = met_stats(tasks);
    int done = 0;
    for (const Task &task : tasks) done += task.done;
    ostringstream out;
    out << "REPORT tasks=" << tasks.size() << " done=" << done
        << " pending=" << tasks.size() - static_cast<size_t>(done)
        << " total=" << stats.total << " avg=" << stats.avg
        << " median=" << stats.median << " p90=" << stats.p90
        << " late=" << plan.late << " total_late=" << plan.total_late
        << " version=" << version;
    return out.str();
}

}  // namespace engine
