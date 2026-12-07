#include "app.hpp"

#include <algorithm>

using namespace std;

namespace app {

Trend trend_metrics(const Series &series, size_t window) {
    size_t length = series.length();
    size_t width = window == 0 ? length : window;
    size_t start = length - width;
    Trend trend;
    trend.window = width;
    trend.first = series.values[start];
    trend.last = series.values[length - 1];
    trend.delta = trend.last - trend.first;
    long long gross = 0;
    for (size_t index = start + 1; index < length; index += 1) {
        long long diff = static_cast<long long>(series.values[index]) -
                         series.values[index - 1];
        gross += diff >= 0 ? diff : -diff;
    }
    trend.gross = gross;
    if (gross == 0) {
        trend.score = 0;
    } else if (trend.delta >= 0) {
        trend.score = (static_cast<long long>(trend.delta) * 10000) / gross;
    } else {
        trend.score = -((static_cast<long long>(-trend.delta) * 10000) / gross);
    }
    trend.vol = gross / static_cast<long long>(width - 1);
    trend.dir = classify_score(trend.score);
    return trend;
}

Stats statistics(const Store &store) {
    Stats stat;
    stat.series = static_cast<int>(store.items.size());
    if (stat.series == 0) {
        return stat;
    }
    stat.points = static_cast<long long>(store.total_points());
    stat.mean_len = stat.points / stat.series;
    vector<int> latest;
    vector<const Series *> all = store.ordered();
    const Series *best = all[0];
    Trend best_trend = trend_metrics(*best, 0);
    for (const Series *series : all) {
        Trend trend = trend_metrics(*series, 0);
        if (trend.dir == DIR_UP) {
            stat.up += 1;
        } else if (trend.dir == DIR_DOWN) {
            stat.down += 1;
        } else {
            stat.flat += 1;
        }
        latest.push_back(series->latest());
        if (trend.score > best_trend.score ||
            (trend.score == best_trend.score && trend.vol < best_trend.vol) ||
            (trend.score == best_trend.score && trend.vol == best_trend.vol &&
             series->id < best->id)) {
            best = series;
            best_trend = trend;
        }
    }
    sort(latest.begin(), latest.end());
    int middle = stat.series / 2;
    if (stat.series % 2 == 1) {
        stat.median = latest[middle];
    } else {
        long long total = static_cast<long long>(latest[middle - 1]) + latest[middle];
        stat.median = static_cast<int>(total >= 0 ? total / 2 : -((-total) / 2));
    }
    stat.best = best->id;
    stat.best_score = best_trend.score;
    return stat;
}

}  // namespace app
