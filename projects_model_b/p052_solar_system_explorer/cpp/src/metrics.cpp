#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::median_of(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    const size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

map<string, i64> engine::summarize(const vector<Mission> &missions) {
    i64 total = 0;
    i64 maximum = 0;
    vector<i64> values;
    for (const Mission &mission : missions) {
        total += mission.science;
        values.push_back(mission.science);
        maximum = max<i64>(maximum, mission.science);
    }
    const i64 count = static_cast<i64>(values.size());
    const i64 mean = count == 0 ? 0 : total / count;
    return {{"count", count}, {"total", total}, {"mean", mean},
            {"median", median_of(values)}, {"maximum", maximum}};
}

string engine::render_summary(const map<string, i64> &summary) {
    return "SUMMARY missions=" + to_string(summary.at("count")) +
        " science_total=" + to_string(summary.at("total")) +
        " science_mean=" + to_string(summary.at("mean")) +
        " science_median=" + to_string(summary.at("median")) +
        " science_max=" + to_string(summary.at("maximum"));
}

string engine::render_mission(const Mission &mission) {
    return "MISSION id=" + mission.mid + " at=" + mission.at +
        " fuel=" + to_string(mission.fuel) + "/" + to_string(mission.fuel_max) +
        " hull=" + to_string(mission.hull) + "/" + to_string(mission.hull_max) +
        " credits=" + to_string(mission.credits) + " science=" + to_string(mission.science) +
        " scans=" + to_string(mission.scans) + " lab=" + to_string(mission.lab) +
        " alerts=" + to_string(mission.alerts);
}

string engine::render_rank(size_t place, const Mission &mission) {
    return "RANK rank=" + to_string(place) + " id=" + mission.mid +
        " science=" + to_string(mission.science) + " fuel=" + to_string(mission.fuel) +
        " hull=" + to_string(mission.hull) + " at=" + mission.at;
}
