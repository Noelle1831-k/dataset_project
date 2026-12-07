#include "common.hpp"

using namespace std;
using namespace engine;

void srch::renderRank(Registry &registry, i64 limit, vector<string> &lines) {
    vector<const Layer *> rows;
    for (const auto &entry : registry.layers) {
        if (isLive(entry.second)) {
            rows.push_back(&entry.second);
        }
    }
    sort(rows.begin(), rows.end(), [](const Layer *left, const Layer *right) {
        const i64 leftScore = met::score(*left);
        const i64 rightScore = met::score(*right);
        if (leftScore != rightScore) {
            return leftScore > rightScore;
        }
        if (left->strokes != right->strokes) {
            return left->strokes > right->strokes;
        }
        return left->id < right->id;
    });
    vector<i64> values;
    i64 position = 1;
    for (const Layer *layer : rows) {
        if (static_cast<i64>(values.size()) >= limit) {
            break;
        }
        const i64 value = met::score(*layer);
        values.push_back(value);
        lines.push_back(met::rankLine(position, *layer, value));
        position += 1;
    }
    i64 mean = 0;
    i64 median = 0;
    met::aggregate(values, mean, median);
    lines.push_back(met::rankFooter(static_cast<i64>(values.size()), mean, median));
}
