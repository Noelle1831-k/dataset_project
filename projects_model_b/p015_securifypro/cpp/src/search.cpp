#include "common.hpp"

using namespace std;
using namespace engine;

vector<Asset> engine::filterAssets(const Registry& registry, const string& kind,
                                   const string& status, bool has_min, i64 min_risk,
                                   bool has_max, i64 max_risk) {
    vector<Asset> selected;
    for (const Asset& asset : registry.allAssets()) {
        if (!kind.empty() && asset.kind != kind) {
            continue;
        }
        if (!status.empty() && statusOf(asset) != status) {
            continue;
        }
        i64 score = riskOf(asset);
        if (has_min && score < min_risk) {
            continue;
        }
        if (has_max && score >= max_risk) {
            continue;
        }
        selected.push_back(asset);
    }
    sort(selected.begin(), selected.end(), [](const Asset& left, const Asset& right) {
        return left.asset_id < right.asset_id;
    });
    return selected;
}

vector<Asset> engine::leaderboardAssets(const Registry& registry, i64 limit) {
    vector<Asset> ranked = registry.allAssets();
    sort(ranked.begin(), ranked.end(), [](const Asset& left, const Asset& right) {
        i64 left_risk = riskOf(left);
        i64 right_risk = riskOf(right);
        if (left_risk != right_risk) {
            return left_risk > right_risk;
        }
        return left.asset_id < right.asset_id;
    });
    if (limit < 0) {
        limit = 0;
    }
    if (static_cast<size_t>(limit) < ranked.size()) {
        ranked.resize(static_cast<size_t>(limit));
    }
    return ranked;
}

void engine::riskExtremes(const Registry& registry, i64& minimum, i64& maximum) {
    minimum = 0;
    maximum = 0;
    bool first = true;
    for (const Asset& asset : registry.allAssets()) {
        i64 score = riskOf(asset);
        if (first) {
            minimum = score;
            maximum = score;
            first = false;
        } else {
            minimum = min(minimum, score);
            maximum = max(maximum, score);
        }
    }
}
