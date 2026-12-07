#include "app.hpp"

int duration_of(const Leg &leg) {
    return leg.end - leg.start;
}

long long speed_index(const Leg &leg) {
    int dur = leg.end - leg.start;
    if (dur <= 0) {
        return 0;
    }
    return (static_cast<long long>(leg.dist) * 6000) / dur;
}

long long value_of(const Leg &leg) {
    return speed_index(leg) +
           (static_cast<long long>(leg.dist) * 50) / (leg.cost + 1);
}

static long long lower_median(vector<int> values) {
    std::sort(values.begin(), values.end());
    if (values.empty()) {
        return 0;
    }
    std::size_t idx = (values.size() - 1) / 2;
    return values[idx];
}

vector<string> stats(Store &st) {
    vector<string> ids = store_ids(st);
    int count = static_cast<int>(ids.size());
    long long total_dist = 0;
    long long total_dur = 0;
    long long total_cost = 0;
    vector<int> durations;
    for (int i = 0; i < count; i += 1) {
        const Leg &leg = st.routes[ids[i]];
        total_dist += leg.dist;
        total_cost += leg.cost;
        int span = duration_of(leg);
        total_dur += span;
        durations.push_back(span);
    }
    vector<string> lines;
    if (count == 0) {
        lines.push_back("STATS 0 0 0 0 0 0 0 -");
        lines.push_back("MODES 0 0 0 0 0 0");
        return lines;
    }
    const Leg *best = NULL;
    long long best_value = -1;
    for (int i = 0; i < count; i += 1) {
        const Leg &leg = st.routes[ids[i]];
        long long cand = value_of(leg);
        if (cand > best_value) {
            best = &leg;
            best_value = cand;
        }
    }
    string line = "STATS " + std::to_string(count) + " " +
                  std::to_string(total_dist) + " " + std::to_string(total_dur) +
                  " " + std::to_string(total_cost) + " " +
                  std::to_string(total_dur / count) + " " +
                  std::to_string(lower_median(durations)) + " " +
                  std::to_string(total_cost / count) + " " + best->id;
    lines.push_back(line);
    const char *modes[] = {"walk", "bike", "bus", "train", "car", "ferry"};
    string mode_line = "MODES";
    for (int m = 0; m < 6; m += 1) {
        int tally = 0;
        for (int i = 0; i < count; i += 1) {
            if (st.routes[ids[i]].mode == modes[m]) {
                tally += 1;
            }
        }
        mode_line += " " + std::to_string(tally);
    }
    lines.push_back(mode_line);
    return lines;
}
