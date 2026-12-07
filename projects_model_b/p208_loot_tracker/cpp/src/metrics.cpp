#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::percentile(const vector<i64> &values, i64 step) {
    if (values.empty()) return 0;
    i64 index = (static_cast<i64>(values.size()) - 1) * step / 100;
    return values[static_cast<size_t>(index)];
}

i64 engine::medianOf(const vector<i64> &values) {
    i64 count = static_cast<i64>(values.size());
    if (count == 0) return 0;
    i64 middle = count / 2;
    if (count % 2 == 1) return values[static_cast<size_t>(middle)];
    i64 left = values[static_cast<size_t>(middle - 1)];
    i64 right = values[static_cast<size_t>(middle)];
    return (left + right) / 2;
}

bool engine::evaluateMetrics(const vector<Item> &items, i64 clock, Summary &out) {
    i64 count = static_cast<i64>(items.size());
    if (count == 0) return false;
    vector<i64> values;
    values.reserve(items.size());
    i64 totalQty = 0;
    i64 totalValue = 0;
    i64 expired = 0;
    for (const Item &item : items) {
        values.push_back(item.value);
        totalQty += item.qty;
        totalValue += item.value;
        if (statusOf(item, clock) == "EXPIRED") expired += 1;
    }
    sort(values.begin(), values.end());
    out.count = count;
    out.qty = totalQty;
    out.value = totalValue;
    out.mean = totalValue / count;
    out.median = medianOf(values);
    out.p90 = percentile(values, 90);
    out.expired = expired;
    out.active = count - expired;
    return true;
}

string engine::renderReport(const Summary &summary) {
    string line = "OK REPORT count=" + to_string(summary.count);
    line += " qty=" + to_string(summary.qty);
    line += " value=" + to_string(summary.value);
    line += " mean=" + to_string(summary.mean);
    line += " median=" + to_string(summary.median);
    line += " p90=" + to_string(summary.p90);
    line += " expired=" + to_string(summary.expired);
    line += " active=" + to_string(summary.active);
    return line;
}
