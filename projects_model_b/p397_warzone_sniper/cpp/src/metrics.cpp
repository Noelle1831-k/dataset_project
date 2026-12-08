#include "common.hpp"

#include <algorithm>
#include <sstream>

using namespace std;

namespace engine {
namespace {

i64 median_of(vector<i64> values) {
    const size_t count = values.size();
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

i64 percentile_of(const vector<i64> &values, i64 percentage) {
    if (values.empty()) {
        return 0;
    }
    const i64 count = static_cast<i64>(values.size());
    i64 rank = (percentage * count + 99) / 100;
    const size_t index = static_cast<size_t>(max<i64>(0, rank - 1));
    return values[index];
}

}  // namespace

string metrics_render_row(const string &prefix, const Target &target) {
    ostringstream output;
    output << prefix << " id=" << target.ident << " distance=" << target.distance
           << " threat=" << target.threat << " priority=" << target.priority
           << " armor=" << target.armor
           << " status=" << domain_target_label(target.state)
           << " hp=" << target.hp << " shots=" << target.shots
           << " score=" << target.best;
    return output.str();
}

string metrics_summarize(const Registry &registry) {
    const auto &items = registry.items();
    const i64 total = static_cast<i64>(items.size());
    i64 active = 0;
    for (const auto &entry : items) {
        if (entry.second.active()) {
            ++active;
        }
    }
    if (total == 0) {
        return "STATS total=0 active=0 mean_distance=0 median_distance=0 "
               "p90_distance=0 mean_threat=0 max_threat=0 outliers=0";
    }
    vector<i64> distances;
    i64 distance_sum = 0;
    i64 threat_sum = 0;
    i64 max_threat = 0;
    for (const auto &entry : items) {
        const Target &target = entry.second;
        distances.push_back(target.distance);
        distance_sum += target.distance;
        threat_sum += target.threat;
        max_threat = max(max_threat, target.threat);
    }
    sort(distances.begin(), distances.end());
    const i64 mean_distance = distance_sum / total;
    const i64 median_distance = median_of(distances);
    const i64 p90_distance = percentile_of(distances, 90);
    const i64 mean_threat = threat_sum / total;
    i64 outliers = 0;
    for (i64 value : distances) {
        if (value > mean_distance * 2) {
            ++outliers;
        }
    }
    ostringstream output;
    output << "STATS total=" << total << " active=" << active
           << " mean_distance=" << mean_distance
           << " median_distance=" << median_distance
           << " p90_distance=" << p90_distance
           << " mean_threat=" << mean_threat
           << " max_threat=" << max_threat << " outliers=" << outliers;
    return output.str();
}

}  // namespace engine
