#include "app.hpp"

using namespace std;

int road_score(const Road &road) {
    return road.quality * 100 + (10 - road.traffic) * 50;
}

vector<RankRow> rank_roads(const Store &store, int limit, int min_quality, int max_traffic) {
    vector<Road> candidates;
    for (const Road &road : store.all()) {
        if (matches_filters(road, min_quality, max_traffic)) {
            candidates.push_back(road);
        }
    }
    if (candidates.empty()) {
        return {};
    }
    sort(candidates.begin(), candidates.end(), [](const Road &left, const Road &right) {
        int left_score = road_score(left);
        int right_score = road_score(right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        if (left.distance != right.distance) {
            return left.distance < right.distance;
        }
        return left.id < right.id;
    });
    vector<RankRow> rows;
    int amount = min(limit, static_cast<int>(candidates.size()));
    for (int index = 0; index < amount; index += 1) {
        rows.push_back(RankRow{index + 1, candidates[index], road_score(candidates[index])});
    }
    return rows;
}
