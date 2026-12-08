#include "common.hpp"
using namespace std;
using namespace engine;

vector<vector<i64>> engine::filterRows(const vector<vector<i64>> &rows,
                                       size_t column, i64 low, i64 high) {
    vector<vector<i64>> kept;
    for (const vector<i64> &row : rows) {
        if (row[column] >= low && row[column] <= high) kept.push_back(row);
    }
    return kept;
}

vector<vector<i64>> engine::dedupeRows(const vector<vector<i64>> &rows) {
    set<vector<i64>> seen;
    vector<vector<i64>> kept;
    for (const vector<i64> &row : rows) {
        if (seen.insert(row).second) kept.push_back(row);
    }
    return kept;
}

vector<vector<i64>> engine::sortRows(const vector<vector<i64>> &rows, size_t column) {
    vector<vector<i64>> ordered = rows;
    stable_sort(ordered.begin(), ordered.end(),
                [column](const vector<i64> &left, const vector<i64> &right) {
        if (left[column] != right[column]) return left[column] < right[column];
        return left < right;
    });
    return ordered;
}

vector<vector<i64>> engine::reverseRows(const vector<vector<i64>> &rows) {
    vector<vector<i64>> reversed(rows.rbegin(), rows.rend());
    return reversed;
}

size_t engine::uniqueCount(const vector<vector<i64>> &rows) {
    set<vector<i64>> seen(rows.begin(), rows.end());
    return seen.size();
}

i64 engine::tableValue(const Dataset &dataset, const string &metric) {
    if (metric == "rows") return static_cast<i64>(dataset.rows.size());
    if (metric == "unique") return static_cast<i64>(uniqueCount(dataset.rows));
    i64 total = 0;
    for (const vector<i64> &row : dataset.rows) {
        for (i64 value : row) total += value;
    }
    return total;
}

vector<Ranked> engine::rankTables(const vector<Dataset *> &datasets,
                                  const string &metric, i64 top) {
    vector<Ranked> scored;
    for (Dataset *dataset : datasets) {
        scored.push_back(Ranked{dataset->id, tableValue(*dataset, metric)});
    }
    sort(scored.begin(), scored.end(), [](const Ranked &left, const Ranked &right) {
        if (left.value != right.value) return left.value > right.value;
        return left.id < right.id;
    });
    if (static_cast<size_t>(top) < scored.size()) {
        scored.resize(static_cast<size_t>(top));
    }
    return scored;
}
