#include "common.hpp"

using namespace std;
using namespace engine;

Series engine::makeSeries(const string &ident, const string &label) {
    Series series;
    series.ident = ident;
    series.label = label;
    return series;
}

i64 engine::latestPeriod(const Series &series) {
    if (series.points.empty()) { return 0; }
    return series.points.back().first;
}

size_t engine::findIndex(const Series &series, i64 period) {
    for (size_t index = 0; index < series.points.size(); index += 1) {
        if (series.points[index].first == period) { return index; }
    }
    return series.points.size();
}

bool engine::canAppend(const Series &series, i64 period) {
    return series.points.empty() || period > latestPeriod(series);
}

bool engine::appendPoint(Series &series, i64 period, i64 value) {
    if (!canAppend(series, period)) { return false; }
    series.points.push_back(make_pair(period, value));
    return true;
}

bool engine::removePoint(Series &series, i64 period) {
    size_t index = findIndex(series, period);
    if (index >= series.points.size()) { return false; }
    series.points.erase(series.points.begin() + static_cast<long>(index));
    return true;
}

vector<i64> engine::valuesOf(const Series &series) {
    vector<i64> result;
    result.reserve(series.points.size());
    for (const auto &point : series.points) {
        result.push_back(point.second);
    }
    return result;
}

vector<pair<i64, i64>> engine::windowPoints(const Series &series, i64 window) {
    if (window <= 0 || window >= static_cast<i64>(series.points.size())) {
        return series.points;
    }
    size_t count = static_cast<size_t>(window);
    return vector<pair<i64, i64>>(series.points.end() - static_cast<long>(count),
                                  series.points.end());
}
