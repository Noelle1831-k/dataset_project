#include "common.hpp"

using namespace std;
using namespace engine;

Summary engine::summaryOf(const Registry& registry) {
    Summary values;
    values.total = static_cast<i64>(registry.size());
    int safe = 0;
    int watch = 0;
    int alert = 0;
    registry.stateCounts(safe, watch, alert);
    values.safe = safe;
    values.watch = watch;
    values.alert = alert;
    if (values.total == 0) {
        return values;
    }
    vector<i64> scores;
    scores.reserve(registry.size());
    for (const Asset& asset : registry.allAssets()) {
        scores.push_back(riskOf(asset));
    }
    sort(scores.begin(), scores.end());
    i64 total_score = 0;
    for (i64 score : scores) {
        total_score += score;
    }
    values.mean = total_score / values.total;
    values.median = scores[static_cast<size_t>(values.total / 2)];
    i64 index = (90 * values.total + 99) / 100 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= values.total) {
        index = values.total - 1;
    }
    values.p90 = scores[static_cast<size_t>(index)];
    values.maximum = scores.back();
    return values;
}

int engine::alertCount(const Registry& registry) {
    return registry.alertCount();
}

string engine::formatSummary(const Summary& values) {
    return "SUMMARY total=" + to_string(values.total) + " safe=" + to_string(values.safe) +
           " watch=" + to_string(values.watch) + " alert=" + to_string(values.alert) +
           " mean=" + to_string(values.mean) + " median=" + to_string(values.median) +
           " p90=" + to_string(values.p90) + " max=" + to_string(values.maximum);
}

string engine::formatAsset(const Asset& asset) {
    return "ASSET id=" + asset.asset_id + " kind=" + asset.kind +
           " risk=" + to_string(riskOf(asset)) + " status=" + statusOf(asset);
}

string engine::formatRank(i64 rank, const Asset& asset) {
    return "RANK rank=" + to_string(rank) + " id=" + asset.asset_id +
           " risk=" + to_string(riskOf(asset)) + " status=" + statusOf(asset);
}

string engine::formatReport(const Asset& asset) {
    return "REPORT id=" + asset.asset_id + " kind=" + asset.kind +
           " criticality=" + to_string(asset.criticality) +
           " exposure=" + to_string(asset.exposure) +
           " threat=" + to_string(asset.threat) +
           " risk=" + to_string(riskOf(asset)) + " status=" + statusOf(asset);
}
