#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::signedDiv(i64 numerator, i64 denominator) {
    if (denominator <= 0) { return 0; }
    i64 magnitude = (numerator < 0 ? -numerator : numerator) / denominator;
    return numerator >= 0 ? magnitude : -magnitude;
}

i64 engine::metricValue(const Series &series, const string &metric, bool &eligible) {
    eligible = false;
    i64 count = static_cast<i64>(series.points.size());
    if (metric == "growth") {
        if (count < 2) { return 0; }
        eligible = true;
        return series.points.back().second - series.points.front().second;
    }
    if (metric == "volatility") {
        if (count < 2) { return 0; }
        vector<i64> values = valuesOf(series);
        i64 minimum = values.front();
        i64 maximum = values.front();
        for (i64 value : values) {
            if (value < minimum) { minimum = value; }
            if (value > maximum) { maximum = value; }
        }
        eligible = true;
        return maximum - minimum;
    }
    if (metric == "mean") {
        if (count < 1) { return 0; }
        i64 total = 0;
        for (i64 value : valuesOf(series)) { total += value; }
        eligible = true;
        return signedDiv(total, count);
    }
    return 0;
}

vector<Ranked> engine::rankSeries(const vector<Series *> &items,
                                  const string &metric, i64 topk) {
    vector<Ranked> scored;
    for (Series *series : items) {
        bool eligible = false;
        i64 value = metricValue(*series, metric, eligible);
        if (eligible) {
            Ranked row;
            row.series = series;
            row.value = value;
            scored.push_back(row);
        }
    }
    sort(scored.begin(), scored.end(), [](const Ranked &left, const Ranked &right) {
        if (left.value != right.value) { return left.value > right.value; }
        return left.series->ident < right.series->ident;
    });
    if (topk < static_cast<i64>(scored.size())) {
        scored.resize(static_cast<size_t>(topk));
    }
    return scored;
}

vector<string> engine::renderRank(const vector<Ranked> &ranked,
                                  const string &metric) {
    vector<string> lines;
    lines.push_back("OK RANK metric=" + metric + " n=" + to_string(ranked.size()));
    i64 position = 1;
    for (const Ranked &row : ranked) {
        lines.push_back("RANK pos=" + to_string(position) + " id="
            + row.series->ident + " value=" + to_string(row.value)
            + " points=" + to_string(row.series->points.size()));
        position += 1;
    }
    return lines;
}

vector<Series *> engine::selectSeries(const vector<Series *> &items, i64 min_points) {
    vector<Series *> selected;
    i64 floor = min_points > 0 ? min_points : 0;
    for (Series *series : items) {
        if (static_cast<i64>(series->points.size()) >= floor) {
            selected.push_back(series);
        }
    }
    return selected;
}
