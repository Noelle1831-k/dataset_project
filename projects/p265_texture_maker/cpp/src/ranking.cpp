#include "app.hpp"

vector<int> color_counts(const Canvas &canvas) {
    vector<int> counts(256, 0);
    for (size_t i = 0; i < canvas.grid.size(); i += 1) {
        counts[static_cast<size_t>(canvas.grid[i])] += 1;
    }
    return counts;
}

bool comes_before(const RankPair &left, const RankPair &right) {
    if (left.count != right.count) {
        return left.count > right.count;
    }
    return left.value < right.value;
}

vector<RankPair> top_pairs(const Canvas &canvas, int limit) {
    vector<int> counts = color_counts(canvas);
    vector<RankPair> pairs;
    for (int value = 0; value < 256; value += 1) {
        if (counts[static_cast<size_t>(value)] > 0) {
            RankPair item;
            item.value = value;
            item.count = counts[static_cast<size_t>(value)];
            pairs.push_back(item);
        }
    }
    for (size_t i = 1; i < pairs.size(); i += 1) {
        RankPair key = pairs[i];
        size_t j = i;
        while (j > 0 && !comes_before(pairs[j - 1], key)) {
            pairs[j] = pairs[j - 1];
            j -= 1;
        }
        pairs[j] = key;
    }
    if (limit >= 0 && limit < static_cast<int>(pairs.size())) {
        pairs.resize(static_cast<size_t>(limit));
    }
    return pairs;
}

string rank_report(const Canvas &canvas, int limit) {
    vector<RankPair> pairs = top_pairs(canvas, limit);
    string out = "RANK " + to_string(pairs.size());
    for (size_t i = 0; i < pairs.size(); i += 1) {
        out += " " + to_string(pairs[i].value) + " " + to_string(pairs[i].count);
    }
    return out;
}
