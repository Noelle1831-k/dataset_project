#include "common.hpp"

using namespace std;

namespace engine {
namespace met {

i64 meanScore(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 medianScore(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 percentileNearest(const vector<i64> &values, i64 percentile) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 rank = (percentile * static_cast<i64>(ordered.size()) + 99) / 100;
    i64 index = rank - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= static_cast<i64>(ordered.size())) {
        index = static_cast<i64>(ordered.size()) - 1;
    }
    return ordered[static_cast<size_t>(index)];
}

string renderCamera(const Camera &camera) {
    return "CAM id=" + camera.cid + " zone=" + camera.zone +
           " status=" + camera.status +
           " priority=" + to_string(camera.priority) +
           " risk=" + to_string(dom::cameraRisk(camera)) +
           " events=" + to_string(camera.events) +
           " alerts=" + to_string(camera.alerts);
}

string buildReport(const Registry &registry) {
    vector<Camera> cameras = registry.values();
    StateCounts counts = registry.stateCounts();
    vector<i64> values;
    i64 highRisk = 0;
    for (const Camera &camera : cameras) {
        i64 risk = dom::cameraRisk(camera);
        values.push_back(risk);
        if (risk >= ALERT_LEVEL) {
            highRisk += 1;
        }
    }
    return "REPORT cameras=" + to_string(cameras.size()) +
           " online=" + to_string(counts.online) +
           " offline=" + to_string(counts.offline) +
           " tampered=" + to_string(counts.tampered) +
           " events=" + to_string(registry.totalEvents) +
           " alerts=" + to_string(registry.totalAlerts) +
           " meanrisk=" + to_string(meanScore(values)) +
           " medianrisk=" + to_string(medianScore(values)) +
           " p90risk=" + to_string(percentileNearest(values, 90)) +
           " highrisk=" + to_string(highRisk);
}

} // namespace met
} // namespace engine
