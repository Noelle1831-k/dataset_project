#include "common.hpp"

using namespace std;

namespace engine {

i64 trunc_div(i64 total, i64 count) {
    if (count <= 0) {
        return 0;
    }
    if (total >= 0) {
        return total / count;
    }
    return -((-total) / count);
}

i64 average(const vector<i64> &values) {
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return trunc_div(total, static_cast<i64>(values.size()));
}

i64 median_x2(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    const size_t n = ordered.size();
    if (n % 2 == 1) {
        return ordered[n / 2] * 2;
    }
    return ordered[n / 2 - 1] + ordered[n / 2];
}

i64 percentile_90(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    const i64 n = static_cast<i64>(ordered.size());
    const i64 index = (9 * (n - 1)) / 10;
    return ordered[static_cast<size_t>(index)];
}

i64 count_outliers(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    const i64 mid_x2 = median_x2(values);
    i64 count = 0;
    for (i64 value : values) {
        i64 delta = value * 2 - mid_x2;
        if (delta < 0) {
            delta = -delta;
        }
        if (delta > 1200) {
            count += 1;
        }
    }
    return count;
}

vector<string> render_report(const Registry &reg) {
    if (reg.size() == 0) {
        throw ProtocolError("ERR EMPTY");
    }
    vector<Vehicle> records;
    for (const string &vid : registry_ids(reg)) {
        const Vehicle *vehicle = registry_find(reg, vid);
        if (vehicle != nullptr) {
            records.push_back(*vehicle);
        }
    }
    vector<i64> delays;
    vector<i64> scores;
    for (const Vehicle &vehicle : records) {
        delays.push_back(vehicle.delay_sec);
        scores.push_back(score_of(vehicle));
    }
    vector<string> lines{"COUNT " + to_string(records.size())};
    for (const string &mode : modes()) {
        lines.push_back("MODE " + mode + " " +
                        to_string(registry_mode_count(reg, mode)));
    }
    lines.push_back("TOTAL_PASSENGERS " + to_string(registry_total_passengers(reg)));
    lines.push_back("AVG_DELAY " + to_string(average(delays)));
    lines.push_back("MEDIAN_DELAY_X2 " + to_string(median_x2(delays)));
    lines.push_back("MAX_DELAY " + to_string(*max_element(delays.begin(), delays.end())));
    lines.push_back("MIN_DELAY " + to_string(*min_element(delays.begin(), delays.end())));
    lines.push_back("AVG_SCORE " + to_string(average(scores)));
    lines.push_back("P90_DELAY " + to_string(percentile_90(delays)));
    lines.push_back("OUTLIERS " + to_string(count_outliers(delays)));
    return lines;
}

}  // namespace engine
