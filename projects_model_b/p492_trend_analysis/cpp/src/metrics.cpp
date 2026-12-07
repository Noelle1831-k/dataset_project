#include "common.hpp"

using namespace std;
using namespace engine;

Summary engine::summarize(const vector<Entity> &items) {
    Summary result;
    if (items.empty()) return result;
    vector<i64> scores;
    scores.reserve(items.size());
    for (const Entity &entity : items) scores.push_back(trend_score(entity));
    sort(scores.begin(), scores.end());
    const size_t size = scores.size();
    i64 total = 0;
    for (i64 value : scores) total += value;
    result.count = static_cast<i64>(size);
    result.mean = total / static_cast<i64>(size);
    if (size % 2 == 1) {
        result.median = scores[size / 2];
    } else {
        result.median = (scores[size / 2 - 1] + scores[size / 2]) / 2;
    }
    const size_t rank = static_cast<size_t>((9 * static_cast<i64>(size) + 9) / 10);
    result.p90 = scores[rank - 1];
    const i64 limit = (result.mean * 3) / 2;
    for (i64 value : scores) {
        if (value > limit) ++result.outliers;
    }
    const Entity *best = &items[0];
    for (const Entity &entity : items) {
        const i64 candidate = trend_score(entity);
        const i64 incumbent = trend_score(*best);
        if (candidate > incumbent || (candidate == incumbent && entity.id < best->id)) {
            best = &entity;
        }
    }
    result.top = best->id;
    return result;
}

vector<string> engine::run_report(const vector<Entity> &items) {
    const Summary result = summarize(items);
    return {"REPORT count=" + to_string(result.count)
            + " mean=" + to_string(result.mean)
            + " median=" + to_string(result.median)
            + " p90=" + to_string(result.p90)
            + " outliers=" + to_string(result.outliers)
            + " top=" + result.top};
}
