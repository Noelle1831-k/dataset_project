#include "common.hpp"

namespace engine {
using namespace std;

i64 average_metric(const User &user, const string &metric) {
    i64 total = 0;
    i64 count = 0;
    for (const Record &record : user.records) {
        if (record.metric == metric) {
            total += record.value;
            count += 1;
        }
    }
    return count > 0 ? total / count : 0;
}

map<string, int> metric_counts(const User &user) {
    map<string, int> counts;
    for (const string &metric : metric_order()) {
        counts[metric] = 0;
    }
    for (const Record &record : user.records) {
        counts[record.metric] += 1;
    }
    return counts;
}

i64 median(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 percentile(const vector<i64> &values, int basis_points) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t index = (ordered.size() - 1) * static_cast<size_t>(basis_points) / 10000;
    return ordered[index];
}

int risk_score(const map<string, i64> &averages,
               const map<string, int> &counts) {
    i64 stress = counts.at("stress") > 0 ? averages.at("stress") : 0;
    i64 sleep = counts.at("sleep") > 0 ? averages.at("sleep") : 480;
    i64 steps = counts.at("steps") > 0 ? averages.at("steps") : 8000;
    i64 sleep_penalty = llabs(sleep - 480) / 60 * 5;
    i64 steps_penalty = max<i64>(0, 8000 - steps) / 400;
    i64 total = stress + sleep_penalty + steps_penalty;
    return static_cast<int>(min<i64>(100, total));
}

string build_report(const User &user) {
    map<string, i64> averages;
    for (const string &metric : metric_order()) {
        averages[metric] = average_metric(user, metric);
    }
    map<string, int> counts = metric_counts(user);
    int risk = risk_score(averages, counts);
    ostringstream out;
    out << "REPORT id=" << user.uid << " name=" << user.name
        << " age=" << user.age << " logs=" << user.records.size()
        << " risk=" << risk
        << " steps=" << averages["steps"]
        << " sleep=" << averages["sleep"]
        << " nutrition=" << averages["nutrition"]
        << " stress=" << averages["stress"]
        << " exercise=" << averages["exercise"];
    return out.str();
}

string format_rank(int rank, const User &user, i64 average) {
    ostringstream out;
    out << "RANK rank=" << rank << " id=" << user.uid
        << " name=" << user.name << " avg=" << average;
    return out.str();
}

}  // namespace engine
