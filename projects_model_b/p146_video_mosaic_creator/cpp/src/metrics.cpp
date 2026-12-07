#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::medianMs(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    return ordered[(ordered.size() - 1) / 2];
}

i64 engine::percentileMs(const vector<i64> &values, i64 percent) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 index = (static_cast<i64>(ordered.size()) * percent) / 100;
    if (index >= static_cast<i64>(ordered.size())) {
        index = static_cast<i64>(ordered.size()) - 1;
    }
    return ordered[static_cast<size_t>(index)];
}

i64 engine::outlierCount(const vector<i64> &values, i64 medianValue) {
    i64 limit = medianValue * 2;
    i64 total = 0;
    for (size_t i = 0; i < values.size(); ++i) {
        if (values[i] > limit) {
            total += 1;
        }
    }
    return total;
}

RenderStats engine::summarize(const vector<Effect> &effects, i64 capacityValue) {
    RenderStats stats;
    vector<i64> values;
    i64 total = 0;
    i64 loop = 0;
    for (size_t i = 0; i < effects.size(); ++i) {
        i64 eff = effects[i].eff;
        values.push_back(eff);
        total += eff;
        if (eff > loop) {
            loop = eff;
        }
    }
    stats.filled = static_cast<i64>(values.size());
    stats.capacity = capacityValue;
    stats.loopMs = loop;
    stats.totalMs = total;
    stats.meanMs = average(total, stats.filled);
    stats.medianMs = medianMs(values);
    stats.p90Ms = percentileMs(values, 90);
    stats.outliers = outlierCount(values, stats.medianMs);
    stats.utilBp = capacityValue > 0 ? (stats.filled * SPEED_UNIT) / capacityValue : 0;
    return stats;
}

string engine::formatFilter(i64 minMotion, const string &tag, i64 matched) {
    return "FILTER min_motion=" + to_string(minMotion) + " tag=" + tag +
           " matched=" + to_string(matched);
}

string engine::formatMatch(const Clip &clip, i64 cell) {
    string slot = cell < 0 ? "-" : to_string(cell);
    return "MATCH id=" + clip.id + " dur=" + to_string(clip.durationMs) +
           " motion=" + to_string(clip.motion) + " tag=" + clip.tag + " cell=" + slot;
}

string engine::formatRender(const RenderStats &stats, i64 speedBp) {
    return "RENDER speed_bp=" + to_string(speedBp) + " cells=" + to_string(stats.filled) +
           "/" + to_string(stats.capacity) + " loop_ms=" + to_string(stats.loopMs) +
           " total_ms=" + to_string(stats.totalMs) + " mean_ms=" + to_string(stats.meanMs) +
           " median_ms=" + to_string(stats.medianMs) + " p90_ms=" + to_string(stats.p90Ms) +
           " outliers=" + to_string(stats.outliers) + " util_bp=" + to_string(stats.utilBp);
}

string engine::formatTop(i64 rank, const Effect &row) {
    return "TOP rank=" + to_string(rank) + " id=" + row.clip.id +
           " motion=" + to_string(row.clip.motion) + " eff_ms=" + to_string(row.eff);
}
