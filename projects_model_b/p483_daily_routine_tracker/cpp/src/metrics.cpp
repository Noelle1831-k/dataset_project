#include "common.hpp"

#include <algorithm>
#include <sstream>

using namespace std;

namespace engine {

static i64 lower_median(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    return ordered[(ordered.size() - 1) / 2];
}

Metrics evaluate_metrics(const Routine &routine) {
    Metrics result;
    result.id = routine.id;
    result.name = routine.name;
    result.target = routine.target;
    result.priority = routine.priority;
    result.days = days_label(routine.days_mask);
    vector<i64> logged_values;
    i64 total = 0;
    for (i64 value : routine.logs) {
        if (value >= 0) {
            logged_values.push_back(value);
            total += value;
        }
    }
    result.logged = static_cast<i64>(logged_values.size());
    result.total = total;
    result.mean = result.logged == 0 ? 0 : total / result.logged;
    result.median = lower_median(logged_values);
    result.scheduled = scheduled_count(routine.days_mask);
    i64 met = 0;
    i64 streak = 0;
    i64 current = 0;
    for (int slot = 0; slot < SLOTS; ++slot) {
        if (!is_scheduled(routine.days_mask, slot)) {
            continue;
        }
        i64 value = routine.logs[static_cast<size_t>(slot)];
        if (value >= 0 && value >= routine.target) {
            met += 1;
            current += 1;
            if (current > streak) {
                streak = current;
            }
        } else {
            current = 0;
        }
    }
    result.met = met;
    result.adherence = result.scheduled == 0 ? 0 : met * 10000 / result.scheduled;
    result.streak = streak;
    result.status = status_for(result.logged, result.adherence);
    result.score = result.adherence + routine.priority * 100 + streak * 50;
    return result;
}

i64 metric_value(const Metrics &metrics, const string &metric) {
    if (metric == "minutes") {
        return metrics.total;
    }
    if (metric == "adherence") {
        return metrics.adherence;
    }
    if (metric == "streak") {
        return metrics.streak;
    }
    return metrics.score;
}

string format_report(const Metrics &metrics) {
    ostringstream out;
    out << "REPORT id=" << metrics.id << " name=" << metrics.name
        << " target=" << metrics.target << " priority=" << metrics.priority
        << " days=" << metrics.days << " logged=" << metrics.logged
        << " total=" << metrics.total << " mean=" << metrics.mean
        << " median=" << metrics.median << " met=" << metrics.met
        << " scheduled=" << metrics.scheduled << " adherence=" << metrics.adherence
        << " streak=" << metrics.streak << " status=" << metrics.status
        << " score=" << metrics.score;
    return out.str();
}

string format_board_header(const string &metric, size_t count) {
    ostringstream out;
    out << "LEADERBOARD metric=" << metric << " count=" << count;
    return out.str();
}

string format_rank(size_t rank, const Metrics &metrics, const string &metric) {
    ostringstream out;
    out << "RANK rank=" << rank << " id=" << metrics.id << " metric=" << metric
        << " value=" << metric_value(metrics, metric)
        << " adherence=" << metrics.adherence << " streak=" << metrics.streak
        << " total=" << metrics.total << " priority=" << metrics.priority;
    return out.str();
}

} // namespace engine
