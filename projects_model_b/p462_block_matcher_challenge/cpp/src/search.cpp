#include "common.hpp"

using namespace std;
using namespace engine;

vector<pair<int, int>> engine::select_color_cells(
    const Repository &repository, int color) {
    return repository.cells_for_color(color);
}

vector<ColorRank> engine::rank_colors(const vector<i64> &counts) {
    vector<ColorRank> pairs;
    for (size_t color = 0; color < counts.size(); ++color) {
        ColorRank rank;
        rank.color = static_cast<int>(color);
        rank.count = counts[color];
        pairs.push_back(rank);
    }
    sort(pairs.begin(), pairs.end(), [](const ColorRank &left, const ColorRank &right) {
        if (left.count != right.count) {
            return left.count > right.count;
        }
        return left.color < right.color;
    });
    return pairs;
}

string engine::format_ranking(const vector<ColorRank> &pairs, size_t limit) {
    string body;
    const size_t chosen = min(limit, pairs.size());
    for (size_t index = 0; index < chosen; ++index) {
        if (index > 0) {
            body += ",";
        }
        body += to_string(pairs[index].color) + ":" +
                to_string(pairs[index].count);
    }
    return body;
}

i64 engine::nearest_percentile(const vector<i64> &values, int percent) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    const size_t index = static_cast<size_t>(
        (static_cast<i64>(ordered.size()) - 1) * percent / 100);
    return ordered[index];
}

i64 engine::median_value(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    const size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}
