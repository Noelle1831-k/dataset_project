#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::metMean(const vector<i64> &values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    return total / static_cast<i64>(values.size());
}

i64 engine::metMedian(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

i64 engine::metPercentile(vector<i64> values, i64 percent) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    size_t index = (values.size() - 1) * static_cast<size_t>(percent) / 100;
    return values[index];
}

vector<string> engine::metReport(Registry &registry) {
    vector<Road> roads = registry.ordered();
    Counts counts = registry.counts();
    vector<i64> congestion, minutes;
    for (const Road &road : roads) {
        congestion.push_back(domCongestion(road));
        minutes.push_back(domMinutes(road));
    }
    ostringstream out;
    out << "OK REPORT total=" << counts.total << " open=" << counts.open
        << " closed=" << counts.closed << " mean_congestion_bps=" << metMean(congestion)
        << " median_minutes=" << metMedian(minutes) << " top=" << srchRenderTop(registry, 3);
    return {out.str()};
}
