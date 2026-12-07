#include "common.hpp"

namespace engine {
using namespace std;

namespace {

const i64 kP90 = 90;

}  // namespace

i64 lower_median(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    const size_t index = (values.size() - 1) / 2;
    return values[index];
}

i64 nearest_rank(const vector<i64> &values, i64 percent) {
    if (values.empty()) {
        return 0;
    }
    const i64 index = (static_cast<i64>(values.size()) - 1) * percent / 100;
    return values[static_cast<size_t>(index)];
}

string hot_zone(const vector<Shot> &shots) {
    i64 counts[5] = {0, 0, 0, 0, 0};
    for (size_t idx = 0; idx < shots.size(); ++idx) {
        if (is_made(shots[idx])) {
            counts[zone_index(shots[idx].dist)] += 1;
        }
    }
    size_t best = 0;
    for (size_t idx = 1; idx < 5; ++idx) {
        if (counts[idx] > counts[best]) {
            best = idx;
        }
    }
    if (counts[best] == 0) {
        return "none";
    }
    return zone_values()[best];
}

Summary summarize(const vector<Shot> &shots) {
    Summary stats;
    stats.attempts = static_cast<i64>(shots.size());
    i64 total_dist = 0;
    vector<i64> distances;
    for (size_t idx = 0; idx < shots.size(); ++idx) {
        total_dist += shots[idx].dist;
        distances.push_back(shots[idx].dist);
        if (is_made(shots[idx])) {
            stats.made += 1;
        }
    }
    stats.missed = stats.attempts - stats.made;
    if (stats.attempts > 0) {
        stats.acc_bps = stats.made * 10000 / stats.attempts;
        stats.avg = total_dist / stats.attempts;
    }
    sort(distances.begin(), distances.end());
    stats.median = lower_median(distances);
    stats.p90 = nearest_rank(distances, kP90);
    stats.hot = hot_zone(shots);
    return stats;
}

string format_report(const Athlete &athlete, const Summary &stats, const string &alert) {
    return "REPORT athlete=" + athlete.id + " sport=" + athlete.sport +
           " attempts=" + to_string(stats.attempts) +
           " made=" + to_string(stats.made) +
           " missed=" + to_string(stats.missed) +
           " acc_bps=" + to_string(stats.acc_bps) +
           " avg=" + to_string(stats.avg) +
           " median=" + to_string(stats.median) +
           " p90=" + to_string(stats.p90) +
           " hot=" + stats.hot + " alert=" + alert;
}

vector<string> format_leaderboard(const string &metric, const vector<Entry> &entries) {
    vector<string> lines;
    lines.push_back("LEADERBOARD metric=" + metric + " entries=" + to_string(entries.size()));
    for (size_t idx = 0; idx < entries.size(); ++idx) {
        const Entry &entry = entries[idx];
        lines.push_back("RANK " + to_string(entry.rank) + " id=" + entry.athlete_id +
                        " name=" + entry.name + " sport=" + entry.sport +
                        " attempts=" + to_string(entry.attempts) +
                        " made=" + to_string(entry.made) +
                        " acc_bps=" + to_string(entry.acc_bps));
    }
    return lines;
}

string format_update(const UpdateResult &payload) {
    return "OK UPDATE shot=" + to_string(payload.shot) + " dist=" + to_string(payload.dist) +
           " outcome=" + payload.outcome;
}

}  // namespace engine
