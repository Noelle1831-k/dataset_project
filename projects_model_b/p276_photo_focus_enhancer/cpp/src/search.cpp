#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

namespace {

i64 metric_value(const Stats &stats, const string &key) {
    if (key == "mean") {
        return stats.mean;
    }
    if (key == "contrast") {
        return stats.contrast;
    }
    return stats.score;
}

}  // namespace

vector<Row> collect_rows(Registry &registry, const string &key, i64 low, i64 high) {
    vector<Row> rows;
    for (const Asset &asset : registry.items()) {
        if (asset.samples.empty()) {
            continue;
        }
        Stats stats = evaluate(asset.samples, asset.base, asset.intensity);
        i64 value = metric_value(stats, key);
        if (value < low || value > high) {
            continue;
        }
        Row row;
        row.value = value;
        row.ident = asset.ident;
        row.stats = stats;
        rows.push_back(row);
    }
    return rows;
}

void order_rows(vector<Row> &rows, const string &direction) {
    bool descending = direction == "desc";
    sort(rows.begin(), rows.end(), [descending](const Row &left, const Row &right) {
        if (left.value != right.value) {
            return descending ? left.value > right.value : left.value < right.value;
        }
        return left.ident < right.ident;
    });
}

vector<Row> top_k(const vector<Row> &rows, i64 limit) {
    if (limit <= 0 || limit >= static_cast<i64>(rows.size())) {
        return rows;
    }
    return vector<Row>(rows.begin(), rows.begin() + static_cast<size_t>(limit));
}

vector<string> render_rows(Registry &registry, const vector<Row> &rows) {
    vector<string> lines;
    for (const Row &row : rows) {
        Asset *asset = registry.find(row.ident);
        if (asset != nullptr) {
            lines.push_back(render_row(*asset, row.stats));
        }
    }
    return lines;
}

}  // namespace engine
