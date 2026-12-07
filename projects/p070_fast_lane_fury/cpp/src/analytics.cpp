#include "app.hpp"

using namespace std;

int median_of(const vector<int> &ordered) {
    int n = static_cast<int>(ordered.size());
    if (n == 0) {
        return 0;
    }
    int mid = n / 2;
    if (n % 2 == 1) {
        return ordered[mid];
    }
    long long sum = static_cast<long long>(ordered[mid - 1]) + ordered[mid];
    return static_cast<int>(sum / 2);
}

Stats compute_stats(const State &state) {
    Stats stats;
    stats.cars = static_cast<int>(state.cars.size());
    stats.races = static_cast<int>(state.results.size());
    stats.has_time = false;
    stats.best = 0;
    stats.worst = 0;
    stats.mean = 0;
    stats.median = 0;
    if (stats.races == 0) {
        return stats;
    }
    vector<int> times;
    for (size_t i = 0; i < state.results.size(); i += 1) {
        times.push_back(state.results[i].ms);
    }
    sort(times.begin(), times.end());
    long long total = 0;
    for (size_t i = 0; i < times.size(); i += 1) {
        total += times[i];
    }
    stats.best = times.front();
    stats.worst = times.back();
    stats.mean = static_cast<int>(total / static_cast<long long>(times.size()));
    stats.median = median_of(times);
    stats.has_time = true;
    return stats;
}

string format_stats(const Stats &stats) {
    string out = "STATS cars=" + to_string(stats.cars) + " races=" + to_string(stats.races);
    if (!stats.has_time) {
        return out + " best=- worst=- mean=- median=-";
    }
    return out + " best=" + to_string(stats.best) + " worst=" + to_string(stats.worst) +
           " mean=" + to_string(stats.mean) + " median=" + to_string(stats.median);
}
