#include "common.hpp"

using namespace std;
using namespace engine;

i64 MetricsCalculator::mean_value(const vector<i64> &values) const {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    return total / static_cast<i64>(values.size());
}

i64 MetricsCalculator::median_value(const vector<i64> &values) const {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) return ordered[middle];
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 MetricsCalculator::percentile90(const vector<i64> &values) const {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t index = static_cast<size_t>((9 * static_cast<i64>(ordered.size()) + 9) / 10 - 1);
    return ordered[index];
}

string MetricsCalculator::summary_line(const Registry &registry, const vector<i64> &loads) const {
    Counts totals = registry.counts();
    i64 total = 0;
    for (i64 load : loads) total += load;
    return "SUMMARY employees=" + to_string(totals.employees) + " tasks=" + to_string(totals.tasks) +
           " open=" + to_string(totals.open) + " total_load=" + to_string(total) +
           " mean_load=" + to_string(mean_value(loads)) + " median_load=" + to_string(median_value(loads)) +
           " p90_load=" + to_string(percentile90(loads));
}

string MetricsCalculator::employee_line(const Employee &employee, i64 load) const {
    return "EMP emp=" + employee.emp_id + " name=" + employee.name + " skill=" + to_string(employee.skill) +
           " capacity=" + to_string(employee.capacity) + " load=" + to_string(load) +
           " util=" + to_string(utilization(load, employee.capacity));
}
