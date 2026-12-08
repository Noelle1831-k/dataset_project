#include "common.hpp"
using namespace std;
using namespace engine;

Stats engine::summarize(const vector<ScaleEntity> &entities) {
    vector<int> spans;
    for (const ScaleEntity &entity : entities) {
        spans.push_back(entity_span(entity));
    }
    sort(spans.begin(), spans.end());
    Stats stats;
    stats.count = static_cast<int>(spans.size());
    if (spans.empty()) {
        return stats;
    }
    int total = 0;
    for (int value : spans) {
        total += value;
    }
    stats.mean = total / stats.count;
    stats.median = spans[static_cast<size_t>((stats.count - 1) / 2)];
    int percentile_index = (90 * stats.count + 99) / 100 - 1;
    percentile_index = max(0, min(stats.count - 1, percentile_index));
    stats.p90 = spans[static_cast<size_t>(percentile_index)];
    for (int value : spans) {
        if (abs(value - stats.mean) > 3) {
            stats.outliers += 1;
        }
    }
    return stats;
}

static string join_notes(const vector<int> &notes) {
    string joined;
    for (size_t index = 0; index < notes.size(); ++index) {
        if (index > 0) {
            joined += ",";
        }
        joined += to_string(notes[index]);
    }
    return joined;
}

static string scale_row(const ScaleEntity &entity) {
    return "SCALE id=" + entity.id + " root=" + root_name(entity.root) +
           " scale=" + entity.scale + " notes=" + to_string(entity_notes(entity).size()) +
           " span=" + to_string(entity_span(entity)) + " tempo=" + to_string(entity.tempo) +
           " shift=" + to_string(entity.shift);
}

vector<string> engine::render_operation(const OperationResult &result) {
    if (result.action == "CREATED") {
        return {"OK CREATED id=" + result.entity.id + " root=" + root_name(result.entity.root) +
                " scale=" + result.entity.scale +
                " notes=" + to_string(entity_notes(result.entity).size()) +
                " span=" + to_string(entity_span(result.entity)) +
                " tempo=" + to_string(result.entity.tempo)};
    }
    if (result.action == "TRANSPOSED") {
        return {"OK TRANSPOSED id=" + result.entity.id + " root=" + root_name(result.entity.root) +
                " by=" + to_string(result.by) + " shift=" + to_string(result.entity.shift) +
                " span=" + to_string(entity_span(result.entity))};
    }
    if (result.action == "REMOVED") {
        return {"OK REMOVED id=" + result.entity.id + " remaining=" + to_string(result.remaining)};
    }
    if (result.action == "ROLLBACK") {
        return {"OK ROLLBACK steps=" + to_string(result.steps) +
                " entities=" + to_string(result.entity_count)};
    }
    return {};
}

vector<string> engine::render_filter(const vector<ScaleEntity> &entities) {
    vector<string> lines{"OK FILTER count=" + to_string(entities.size())};
    for (const ScaleEntity &entity : entities) {
        lines.push_back(scale_row(entity));
    }
    return lines;
}

vector<string> engine::render_leaderboard(const RankResult &ranked) {
    Stats stats = summarize(ranked.matches);
    vector<string> lines{"OK LEADERBOARD count=" + to_string(stats.count) +
                         " limit=" + to_string(ranked.limit)};
    for (size_t index = 0; index < ranked.top.size(); ++index) {
        const ScaleEntity &entity = ranked.top[index];
        lines.push_back("RANK position=" + to_string(index + 1) + " id=" + entity.id +
                        " score=" + to_string(entity_score(entity)) +
                        " span=" + to_string(entity_span(entity)) +
                        " notes=" + to_string(entity_notes(entity).size()) +
                        " tempo=" + to_string(entity.tempo));
    }
    lines.push_back("SUMMARY count=" + to_string(stats.count) +
                    " mean_span=" + to_string(stats.mean) +
                    " median_span=" + to_string(stats.median) +
                    " p90_span=" + to_string(stats.p90) +
                    " outliers=" + to_string(stats.outliers));
    return lines;
}

vector<string> engine::render_inspect(const ScaleEntity &entity) {
    vector<int> notes = entity_notes(entity);
    Stats stats = summarize({entity});
    return {"OK INSPECT id=" + entity.id,
            "ROOT note=" + root_name(entity.root) + " pitch=" + to_string(entity.root) +
                " scale=" + entity.scale + " tempo=" + to_string(entity.tempo),
            "NOTES count=" + to_string(notes.size()) +
                " span=" + to_string(entity_span(entity)) + " values=" + join_notes(notes),
            "PROFILE shift=" + to_string(entity.shift) +
                " score=" + to_string(entity_score(entity)),
            "STATS mean=" + to_string(stats.mean) + " median=" + to_string(stats.median) +
                " p90=" + to_string(stats.p90) + " outliers=" + to_string(stats.outliers)};
}
