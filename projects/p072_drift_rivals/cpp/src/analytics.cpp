#include "app.hpp"

using namespace std;

// Aggregate statistics with integer mean/median and report formatting.

long long median_of(vector<long long> values) {
    if (values.size() == 0) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    size_t n = values.size();
    size_t mid = n / 2;
    if (n % 2 == 1) {
        return values[mid];
    }
    long long pair = values[mid - 1] + values[mid];
    return tdiv(pair, 2);
}

Stats build_stats(const World &w) {
    Stats report;
    vector<long long> values;
    vector<int> ids = w.ids();
    for (size_t i = 0; i < ids.size(); i += 1) {
        const Car *car = w.find(ids[i]);
        if (car != NULL) {
            values.push_back(car->best);
        }
    }
    report.cars = static_cast<int>(values.size());
    report.runs = w.runs;
    long long total = 0;
    long long peak = 0;
    for (size_t i = 0; i < values.size(); i += 1) {
        total += values[i];
        if (values[i] > peak) {
            peak = values[i];
        }
    }
    report.total = total;
    report.peak = peak;
    if (report.cars > 0) {
        report.mean = tdiv(total, report.cars);
    } else {
        report.mean = 0;
    }
    report.median = median_of(values);
    report.damaged = w.damaged_count();
    return report;
}

string stats_line(const Stats &s) {
    char buffer[256];
    snprintf(buffer, sizeof(buffer),
             "STATS cars=%d runs=%lld total=%lld mean=%lld median=%lld "
             "max=%lld damaged=%d",
             s.cars, s.runs, s.total, s.mean, s.median, s.peak, s.damaged);
    return string(buffer);
}
