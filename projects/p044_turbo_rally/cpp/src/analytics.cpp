#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

int count_status(const Store &store, int code) {
    int total = 0;
    for (size_t i = 0; i < store.vehicles.size(); i += 1) {
        if (store.vehicles[i].status == code) {
            total += 1;
        }
    }
    return total;
}

int total_damage(const Store &store) {
    int total = 0;
    for (size_t i = 0; i < store.vehicles.size(); i += 1) {
        total += store.vehicles[i].damage;
    }
    return total;
}

int floor_mean(const vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    long long total = 0;
    for (size_t i = 0; i < values.size(); i += 1) {
        total += values[i];
    }
    return static_cast<int>(total / static_cast<long long>(values.size()));
}

int lower_median(const vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    size_t index = (values.size() - 1) / 2;
    return values[index];
}

TimeStats time_stats(const Store &store) {
    vector<Vehicle> rows = finished_rows(store);
    vector<int> times;
    for (size_t i = 0; i < rows.size(); i += 1) {
        times.push_back(rows[i].total_ms);
    }
    sort(times.begin(), times.end());
    TimeStats stats;
    stats.mean = floor_mean(times);
    stats.median = lower_median(times);
    stats.best = times.front();
    stats.worst = times.back();
    stats.best_vid = rows.front().vid;
    return stats;
}

vector<string> format_stats(const Store &store) {
    vector<string> lines;
    lines.push_back("STATS " + to_string(store.vehicles.size()) + " " +
                    to_string(count_status(store, FINISHED)) + " " +
                    to_string(count_status(store, RETIRED)) + " " +
                    to_string(total_damage(store)));
    if (count_status(store, FINISHED) > 0) {
        TimeStats stats = time_stats(store);
        lines.push_back("TIMES " + to_string(stats.mean) + " " + to_string(stats.median) +
                        " " + to_string(stats.best) + " " + to_string(stats.worst));
        lines.push_back("BEST " + stats.best_vid);
    }
    return lines;
}

vector<string> do_stats(Store &store, const vector<string> &tokens, bool &changed) {
    changed = false;
    if (!parse_count(tokens, 1, 1)) {
        return {ERR_ARGS};
    }
    return format_stats(store);
}

string summary(const Store &store) {
    return "GARAGE " + to_string(store.vehicles.size()) + " " + to_string(total_damage(store));
}
