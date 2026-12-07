#include "common.hpp"

#include <algorithm>

using namespace std;
using namespace engine;

i64 engine::score_median(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    const size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

MetricsSummary engine::calculate_metrics(const Registry &registry) {
    MetricsSummary summary;
    vector<i64> scores;
    for (int pid = 1; pid <= registry.player_count; ++pid) {
        scores.push_back(registry.player(pid).score);
        summary.total += registry.player(pid).score;
    }
    if (!scores.empty()) {
        summary.mean = summary.total / static_cast<i64>(scores.size());
    }
    summary.median = score_median(scores);
    for (int row = 0; row < registry.rows; ++row) {
        for (int col = 0; col < registry.cols; ++col) {
            const Placement *item = registry.cell(row, col);
            if (item != nullptr && item->points > summary.best) {
                summary.best = item->points;
            }
        }
    }
    map<string, int> tiles;
    for (size_t index = 0; index < TILE_ORDER.size(); ++index) {
        const i64 count = registry.tile_count(static_cast<int>(index));
        if (count > 0) {
            tiles[TILE_ORDER[index]] = static_cast<int>(count);
        }
    }
    summary.tiles = tile_text(tiles);
    return summary;
}

string engine::player_tiles(const Registry &registry, int pid) {
    return tile_text(registry.player(pid).tiles);
}

string engine::format_board_header(const Registry &registry) {
    return "BOARD rows=" + to_string(registry.rows) + " cols=" + to_string(registry.cols) +
           " filled=" + to_string(registry.filled()) +
           " placements=" + to_string(registry.snapshot().placements) +
           " removals=" + to_string(registry.snapshot().removals) +
           " rollbacks=" + to_string(registry.snapshot().rollbacks) +
           " turn=" + to_string(registry.turn) + " target=" + to_string(registry.target);
}

string engine::format_metrics(const Registry &registry) {
    const MetricsSummary summary = calculate_metrics(registry);
    return "METRICS total=" + to_string(summary.total) + " mean=" + to_string(summary.mean) +
           " median=" + to_string(summary.median) + " best=" + to_string(summary.best) +
           " tiles=" + summary.tiles;
}

string engine::format_player(const Registry &registry, int pid) {
    const PlayerState &state = registry.player(pid);
    return "PLAYER id=" + to_string(state.pid) + " score=" + to_string(state.score) +
           " placements=" + to_string(state.placements) + " best=" + to_string(state.best) +
           " tiles=" + player_tiles(registry, pid);
}
