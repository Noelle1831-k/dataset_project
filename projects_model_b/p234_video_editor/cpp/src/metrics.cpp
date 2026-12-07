#include "common.hpp"
using namespace std;
using namespace engine;

static vector<const Clip *> activeClips(const Registry &registry) {
    vector<const Clip *> clips;
    for (const string &ident : registry.order) {
        auto found = registry.clips.find(ident);
        if (found != registry.clips.end()) {
            clips.push_back(&found->second);
        }
    }
    return clips;
}

static i64 occupiedLength(const vector<const Clip *> &clips) {
    vector<pair<i64, i64>> intervals;
    for (const Clip *clip : clips) {
        intervals.push_back({clip->start, clip->start + clip->duration()});
    }
    sort(intervals.begin(), intervals.end());
    i64 occupied = 0;
    bool open = false;
    i64 start = 0;
    i64 end = 0;
    for (const auto &interval : intervals) {
        if (!open) {
            start = interval.first;
            end = interval.second;
            open = true;
        } else if (interval.first <= end) {
            end = max(end, interval.second);
        } else {
            occupied += end - start;
            start = interval.first;
            end = interval.second;
        }
    }
    if (open) {
        occupied += end - start;
    }
    return occupied;
}

static i64 percentile(vector<i64> values, int percent) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t index = static_cast<size_t>((static_cast<i64>(values.size()) - 1) * percent / 100);
    return values[index];
}

static i64 medianValue(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

struct RankRow {
    string asset;
    i64 duration;
    i64 uses;
};

static vector<RankRow> assetRanking(const vector<const Clip *> &clips) {
    unordered_map<string, pair<i64, i64>> totals;
    for (const Clip *clip : clips) {
        auto &entry = totals[clip->asset];
        entry.first += clip->duration();
        entry.second += 1;
    }
    vector<RankRow> rows;
    for (const auto &entry : totals) {
        rows.push_back({entry.first, entry.second.first, entry.second.second});
    }
    sort(rows.begin(), rows.end(), [](const RankRow &a, const RankRow &b) {
        return a.duration > b.duration || (a.duration == b.duration && a.asset < b.asset);
    });
    return rows;
}

vector<string> engine::runReport(const Registry &registry,
                                 const vector<string> &tokens) {
    Values values = parseKv(tokens, {"top"}, {});
    i64 top = intField(values, "top", 3, 0, 5);
    vector<const Clip *> clips = activeClips(registry);
    i64 total = 0;
    vector<i64> durations;
    i64 gain = 0;
    int effects = 0;
    for (const Clip *clip : clips) {
        total += clip->duration();
        durations.push_back(clip->duration());
        gain += clip->gain;
        if (clip->effect != "none") {
            effects += 1;
        }
    }
    i64 occupied = occupiedLength(clips);
    i64 count = static_cast<i64>(clips.size());
    i64 mean = count ? total / count : 0;
    i64 median = medianValue(durations);
    i64 p95 = percentile(durations, 95);
    i64 density = total ? occupied * 10000 / total : 0;
    vector<string> lines = {"OK REPORT assets=" + to_string(registry.assetCount()) +
        " clips=" + to_string(count) + " total_ms=" + to_string(total) +
        " occupied_ms=" + to_string(occupied) + " overlap_ms=" +
        to_string(total - occupied) + " mean_ms=" + to_string(mean) +
        " median_ms=" + to_string(median) + " p95_ms=" + to_string(p95) +
        " effects=" + to_string(effects) + " gain_bp=" + to_string(gain) +
        " density_bp=" + to_string(density)};
    vector<RankRow> ranking = assetRanking(clips);
    for (size_t index = 0; index < ranking.size() &&
         static_cast<i64>(index) < top; ++index) {
        lines.push_back("TOP rank=" + to_string(index + 1) + " asset=" +
            ranking[index].asset + " ms=" + to_string(ranking[index].duration) +
            " clips=" + to_string(ranking[index].uses));
    }
    return lines;
}
