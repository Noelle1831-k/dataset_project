#include "app.hpp"

#include <algorithm>

using namespace std;

static int mean_of(int total, int count) {
    if (count == 0) {
        return 0;
    }
    return total / count;
}

static int median_of(const vector<int> &sorted_values) {
    if (sorted_values.empty()) {
        return 0;
    }
    size_t index = (sorted_values.size() - 1) / 2;
    return sorted_values[index];
}

static int count_outliers(const vector<int> &values, int mean) {
    int hits = 0;
    if (mean <= 0) {
        return hits;
    }
    for (size_t i = 0; i < values.size(); i += 1) {
        if (values[i] > mean * 2) {
            hits += 1;
        }
    }
    return hits;
}

string cmd_stats(Squadron &sq) {
    if (!sq.active) {
        return "ERR NO_INIT";
    }
    vector<int> values;
    int kills = 0;
    int damage = 0;
    for (size_t i = 0; i < sq.planes.size(); i += 1) {
        values.push_back(sq.planes[i].power());
        kills += sq.planes[i].kills;
        damage += sq.planes[i].damage;
    }
    int count = static_cast<int>(values.size());
    int total = 0;
    for (size_t i = 0; i < values.size(); i += 1) {
        total += values[i];
    }
    int mean = mean_of(total, count);
    vector<int> ordered = values;
    sort(ordered.begin(), ordered.end());
    int median = median_of(ordered);
    int maximum = 0;
    int minimum = 0;
    if (count > 0) {
        maximum = ordered[count - 1];
        minimum = ordered[0];
    }
    int outliers = count_outliers(values, mean);
    return "OK STATS " + to_string(count) + " " + to_string(total) + " " + to_string(mean) + " " + to_string(median) + " " + to_string(maximum) + " " + to_string(minimum) + " " + to_string(kills) + " " + to_string(damage) + " " + to_string(outliers);
}
