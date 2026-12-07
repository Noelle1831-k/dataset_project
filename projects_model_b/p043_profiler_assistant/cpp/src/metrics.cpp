#include "common.hpp"

namespace engine {
using namespace std;

namespace {

i64 mean_value(const vector<i64> &values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    i64 count = static_cast<i64>(values.size());
    return (total + count / 2) / count;
}

i64 median_value(const vector<i64> &values) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) return ordered[middle];
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 percentile_value(const vector<i64> &values, int percent) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 count = static_cast<i64>(ordered.size());
    i64 rank = (static_cast<i64>(percent) * count + 99) / 100;
    i64 index = max<i64>(0, min<i64>(rank - 1, count - 1));
    return ordered[static_cast<size_t>(index)];
}

i64 count_outliers(const vector<i64> &values) {
    if (values.empty()) return 0;
    i64 q25 = percentile_value(values, 25);
    i64 q75 = percentile_value(values, 75);
    i64 fence = q75 + 2 * (q75 - q25);
    i64 count = 0;
    for (i64 value : values) {
        if (value > fence) ++count;
    }
    return count;
}

}  // namespace

vector<string> metrics_profile_report(const Profile &profile, const Registry &registry) {
    vector<Profile> records = registry_sorted(registry);
    size_t rank = 1;
    for (const Profile &record : records) {
        i64 left = profile_hotspot(record);
        i64 right = profile_hotspot(profile);
        if (left > right || (left == right && record.id < profile.id)) ++rank;
    }
    ostringstream profile_line;
    profile_line << "PROFILE id=" << profile.id << " cpu=" << profile.cpu
                 << " mem=" << profile.mem << " io=" << profile.io
                 << " calls=" << profile.calls << " total=" << profile_total(profile)
                 << " hotspot=" << profile_hotspot(profile);
    return {
        "OK REPORT id=" + profile.id,
        profile_line.str(),
        "POSITION id=" + profile.id + " rank=" + to_string(rank) +
            " of=" + to_string(records.size()),
    };
}

vector<string> metrics_aggregate_report(const Registry &registry) {
    vector<Profile> records = registry_sorted(registry);
    vector<string> lines{"OK REPORT count=" + to_string(records.size())};
    if (records.empty()) return lines;
    vector<string> pieces;
    for (const string &name : {"cpu", "mem", "io", "calls"}) {
        vector<i64> values;
        for (const Profile &record : records) values.push_back(profile_metric(record, name));
        i64 average = mean_value(values);
        i64 middle = median_value(values);
        i64 ninety = percentile_value(values, 90);
        pieces.push_back(name + "_mean=" + to_string(average));
        pieces.push_back(name + "_median=" + to_string(middle));
        pieces.push_back(name + "_p90=" + to_string(ninety));
    }
    vector<i64> cpu_values;
    for (const Profile &record : records) cpu_values.push_back(record.cpu);
    pieces.push_back("outliers=" + to_string(count_outliers(cpu_values)));
    string summary = "SUMMARY";
    for (const string &piece : pieces) summary += " " + piece;
    lines.push_back(summary);
    return lines;
}

}  // namespace engine
