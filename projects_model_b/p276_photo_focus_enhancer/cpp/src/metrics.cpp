#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Stats evaluate(const vector<i64> &samples, i64 base, i64 intensity) {
    Stats stats;
    i64 count = static_cast<i64>(samples.size());
    stats.n = count;
    i64 total = 0;
    for (i64 value : samples) {
        total += value;
    }
    stats.mean = div_trunc(total, count);
    vector<i64> ordered = samples;
    sort(ordered.begin(), ordered.end());
    if (count % 2 == 1) {
        stats.median = ordered[static_cast<size_t>(count / 2)];
    } else {
        stats.median = div_trunc(ordered[static_cast<size_t>(count / 2 - 1)]
                                 + ordered[static_cast<size_t>(count / 2)], 2);
    }
    i64 index = ((count - 1) * 90) / 100;
    stats.p90 = ordered[static_cast<size_t>(index)];
    stats.contrast = ordered[static_cast<size_t>(count - 1)] - ordered[0];
    i64 energy = 0;
    for (i64 position = 1; position < count; ++position) {
        i64 delta = samples[static_cast<size_t>(position)]
            - samples[static_cast<size_t>(position - 1)];
        energy += delta < 0 ? -delta : delta;
    }
    i64 average_gradient = count > 1 ? energy / (count - 1) : 0;
    stats.score = clamp_value(base + div_trunc(average_gradient * intensity, 100), 0, 1000);
    stats.verdict = verdict_of(stats.score);
    return stats;
}

string render_metrics(const string &ident, const Stats &stats) {
    return "OK METRICS id=" + ident
        + " mean=" + to_string(stats.mean)
        + " median=" + to_string(stats.median)
        + " p90=" + to_string(stats.p90)
        + " contrast=" + to_string(stats.contrast)
        + " score=" + to_string(stats.score)
        + " verdict=" + stats.verdict;
}

string render_row(const Asset &asset, const Stats &stats) {
    return "ROW id=" + asset.ident
        + " score=" + to_string(stats.score)
        + " mean=" + to_string(stats.mean)
        + " contrast=" + to_string(stats.contrast)
        + " verdict=" + stats.verdict;
}

string render_asset(const Asset &asset, i64 score,
                    const string &verdict_name, size_t history) {
    return "ASSET id=" + asset.ident
        + " w=" + to_string(asset.width)
        + " h=" + to_string(asset.height)
        + " base=" + to_string(asset.base)
        + " intensity=" + to_string(asset.intensity)
        + " n=" + to_string(asset.samples.size())
        + " score=" + to_string(score)
        + " verdict=" + verdict_name
        + " history=" + to_string(history);
}

}  // namespace engine
