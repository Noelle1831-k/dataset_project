#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::floorDiv(i64 numerator, i64 denominator) {
    if (numerator >= 0) return numerator / denominator;
    return -(((-numerator) + denominator - 1) / denominator);
}

i64 engine::medianOf(vector<i64> values) {
    sort(values.begin(), values.end());
    size_t size = values.size();
    if (size == 0) return 0;
    size_t middle = size / 2;
    if (size % 2 == 1) return values[middle];
    i64 total = values[middle - 1] + values[middle];
    return floorDiv(total, 2);
}

ColumnStats engine::calculateColumn(const vector<i64> &values) {
    if (values.empty()) return ColumnStats{0, 0, 0, 0};
    i64 total = 0;
    i64 low = values[0];
    i64 high = values[0];
    for (i64 value : values) {
        total += value;
        low = min(low, value);
        high = max(high, value);
    }
    return ColumnStats{total, low, high, medianOf(values)};
}

vector<string> engine::renderReport(const Dataset &dataset) {
    vector<string> lines;
    lines.push_back("OK REPORT " + dataset.id + " rows=" + to_string(dataset.rows.size()) +
                    " unique=" + to_string(uniqueCount(dataset.rows)));
    for (size_t index = 0; index < dataset.columns.size(); ++index) {
        vector<i64> values;
        for (const vector<i64> &row : dataset.rows) values.push_back(row[index]);
        ColumnStats stats = calculateColumn(values);
        lines.push_back("COL " + dataset.columns[index] + " sum=" + to_string(stats.total) +
                        " min=" + to_string(stats.low) + " max=" + to_string(stats.high) +
                        " median=" + to_string(stats.middle));
    }
    return lines;
}
