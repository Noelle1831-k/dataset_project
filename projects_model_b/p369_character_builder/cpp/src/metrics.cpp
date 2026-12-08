#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

namespace {

vector<i64> ordered(const vector<i64> &values) {
    vector<i64> copy = values;
    sort(copy.begin(), copy.end());
    return copy;
}

} // namespace

i64 met_mean(const vector<i64> &values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    return total / static_cast<i64>(values.size());
}

i64 met_median(const vector<i64> &values) {
    if (values.empty()) return 0;
    vector<i64> sorted = ordered(values);
    size_t middle = sorted.size() / 2;
    if (sorted.size() % 2 == 1) return sorted[middle];
    return (sorted[middle - 1] + sorted[middle]) / 2;
}

i64 met_percentile(const vector<i64> &values, i64 percent) {
    if (values.empty()) return 0;
    vector<i64> sorted = ordered(values);
    i64 rank = (percent * static_cast<i64>(sorted.size()) + 99) / 100;
    rank = max<i64>(1, min<i64>(static_cast<i64>(sorted.size()), rank));
    return sorted[static_cast<size_t>(rank - 1)];
}

i64 met_maximum(const vector<i64> &values) {
    return values.empty() ? 0 : *max_element(values.begin(), values.end());
}

i64 met_minimum(const vector<i64> &values) {
    return values.empty() ? 0 : *min_element(values.begin(), values.end());
}

string met_summary(const vector<i64> &values) {
    ostringstream out;
    out << "mean=" << met_mean(values) << " median=" << met_median(values)
        << " p90=" << met_percentile(values, 90)
        << " min=" << met_minimum(values) << " max=" << met_maximum(values);
    return out.str();
}

string met_rank(i64 rank, const Character &character) {
    ostringstream out;
    out << "RANK rank=" << rank << " id=" << character.id
        << " score=" << character.score() << " level=" << character.level
        << " name=" << character.name;
    return out.str();
}

} // namespace engine
