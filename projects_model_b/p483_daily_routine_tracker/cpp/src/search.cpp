#include "common.hpp"

#include <algorithm>

using namespace std;

namespace engine {

vector<Metrics> eligible_metrics(const vector<Routine> &routines,
                                 const string &metric, i64 minimum,
                                 bool has_priority, i64 priority) {
    vector<Metrics> rows;
    for (const Routine &routine : routines) {
        Metrics stats = evaluate_metrics(routine);
        if (has_priority && stats.priority != priority) {
            continue;
        }
        if (metric_value(stats, metric) < minimum) {
            continue;
        }
        rows.push_back(stats);
    }
    return rows;
}

vector<Metrics> build_leaderboard(const vector<Routine> &routines,
                                  const string &metric, i64 limit,
                                  bool has_priority, i64 priority,
                                  i64 minimum) {
    vector<Metrics> rows = eligible_metrics(routines, metric, minimum,
                                            has_priority, priority);
    sort(rows.begin(), rows.end(), [&metric](const Metrics &left, const Metrics &right) {
        i64 left_value = metric_value(left, metric);
        i64 right_value = metric_value(right, metric);
        if (left_value != right_value) {
            return left_value > right_value;
        }
        if (left.adherence != right.adherence) {
            return left.adherence > right.adherence;
        }
        if (left.priority != right.priority) {
            return left.priority > right.priority;
        }
        return left.id < right.id;
    });
    if (rows.size() > static_cast<size_t>(limit)) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}

} // namespace engine
