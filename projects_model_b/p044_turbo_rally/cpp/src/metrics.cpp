#include "common.hpp"
using namespace std;
using namespace engine;

Stats engine::summarize(const vector<i64> &values) {
    Stats stats;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    stats.n = static_cast<i64>(ordered.size());
    if (ordered.empty()) return stats;
    stats.best = ordered.front();
    i64 total = 0;
    for (i64 value : ordered) total += value;
    stats.mean = total / stats.n;
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        stats.median = ordered[middle];
    } else {
        stats.median = (ordered[middle - 1] + ordered[middle]) / 2;
    }
    i64 p90_index = (stats.n * 90 + 99) / 100 - 1;
    if (p90_index < 0) p90_index = 0;
    stats.p90 = ordered[static_cast<size_t>(p90_index)];
    stats.spread = ordered.back() - stats.best;
    i64 cutoff = stats.median > stats.best
        ? stats.median + 2 * (stats.median - stats.best) : stats.median;
    for (i64 value : ordered) {
        if (value > cutoff) stats.outliers += 1;
    }
    return stats;
}

vector<string> engine::report_lines(const Vehicle &car, Registry &registry) {
    size_t attempts = registry.attempt_count(car.id);
    size_t finishes = registry.status_count(car.id, "finished");
    size_t dnfs = registry.status_count(car.id, "dnf");
    vector<i64> values;
    for (const Attempt &row : registry.results()) {
        if (row.id == car.id && row.status == "finished") values.push_back(row.time_ms);
    }
    Stats stats = summarize(values);
    ostringstream head;
    head << "REPORT id=" << car.id << " name=" << car.name << " class=" << car.klass
         << " grip=" << car.grip << " power=" << car.power << " mass=" << car.mass
         << " durability=" << car.durability << " tunes=" << car.tunes;
    ostringstream tail;
    tail << "STATS id=" << car.id << " attempts=" << attempts
         << " finishes=" << finishes << " dnfs=" << dnfs
         << " best_ms=" << stats.best << " mean_ms=" << stats.mean
         << " median_ms=" << stats.median << " p90_ms=" << stats.p90
         << " spread_ms=" << stats.spread << " outliers=" << stats.outliers;
    return {head.str(), tail.str()};
}
