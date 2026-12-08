#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::met_simulate(const Racer &racer, const string &track,
                         const string &weather) {
    auto config = TRACKS.at(track);
    auto effective = dom_effective(racer);
    i64 ability = static_cast<i64>(effective[0]) * config[0] +
                  static_cast<i64>(effective[1]) * config[1] +
                  static_cast<i64>(effective[2]) * config[2];
    if (weather == "RAIN") ability -= max(0, 80 - effective[2]) * 3;
    else if (weather == "FOG") ability -= max(0, 75 - effective[0]) * 2;
    ability = max<i64>(1, ability);
    return static_cast<i64>(config[3]) * 1000 / ability;
}

i64 engine::met_mean(const vector<i64> &values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    return total / static_cast<i64>(values.size());
}

i64 engine::met_median(const vector<i64> &values) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) return ordered[middle];
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 engine::met_percentile(const vector<i64> &values, int percent) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t index = (ordered.size() - 1) * static_cast<size_t>(percent) / 100;
    return ordered[index];
}

int engine::met_outliers(const vector<i64> &values) {
    if (values.empty()) return 0;
    i64 ceiling = met_mean(values) + 50;
    int count = 0;
    for (i64 value : values) {
        if (value > ceiling) ++count;
    }
    return count;
}

vector<string> engine::met_report(Registry &registry, const string &id) {
    Racer *racer = registry.get(id);
    if (racer == nullptr) return {"ERR NOT_FOUND"};
    auto effective = dom_effective(*racer);
    vector<string> lines;
    lines.push_back("PROFILE id=" + racer->id + " vehicle=" + racer->vehicle +
                    " setup=" + racer->setup +
                    " speed=" + to_string(effective[0]) +
                    " accel=" + to_string(effective[1]) +
                    " handling=" + to_string(effective[2]) +
                    " points=" + to_string(racer->points) +
                    " races=" + to_string(racer->races) +
                    " best_ms=" + to_string(racer->best_ms));
    vector<i64> points;
    for (const Racer &entry : registry.all()) points.push_back(entry.points);
    lines.push_back("FIELD racers=" + to_string(points.size()) +
                    " mean_points=" + to_string(met_mean(points)) +
                    " median_points=" + to_string(met_median(points)) +
                    " p90_points=" + to_string(met_percentile(points, 90)) +
                    " outliers=" + to_string(met_outliers(points)));
    return lines;
}
