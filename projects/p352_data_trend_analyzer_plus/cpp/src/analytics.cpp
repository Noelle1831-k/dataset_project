#include "app.hpp"

using namespace std;

long long div_trunc(long long numerator, long long denominator) {
    if (denominator <= 0) {
        return 0;
    }
    if (numerator >= 0) {
        return numerator / denominator;
    }
    return -((-numerator) / denominator);
}

bool compute_stats(const Series &series, Stats &result) {
    vector<Point> points = sorted_points(series);
    if (points.empty()) {
        return false;
    }
    vector<long long> values;
    long long total = 0;
    long long minimum = points[0].y;
    long long maximum = points[0].y;
    for (size_t index = 0; index < points.size(); index += 1) {
        long long value = points[index].y;
        values.push_back(value);
        total += value;
        if (value < minimum) {
            minimum = value;
        }
        if (value > maximum) {
            maximum = value;
        }
    }
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    long long median = 0;
    if (values.size() % 2 == 1) {
        median = values[middle];
    } else {
        median = div_trunc(values[middle - 1] + values[middle], 2);
    }
    long long deviation = 0;
    for (size_t index = 0; index < values.size(); index += 1) {
        if (values[index] >= median) {
            deviation += values[index] - median;
        } else {
            deviation += median - values[index];
        }
    }
    result.n = static_cast<long long>(values.size());
    result.sum = total;
    result.min = minimum;
    result.max = maximum;
    result.mean = div_trunc(total, result.n);
    result.median = median;
    result.mad = div_trunc(deviation, result.n);
    return true;
}

bool compute_trend(const Series &series, Trend &result) {
    vector<Point> points = sorted_points(series);
    if (points.empty()) {
        return false;
    }
    long long count = static_cast<long long>(points.size());
    long long sum_x = 0;
    long long sum_y = 0;
    long long sum_xx = 0;
    long long sum_xy = 0;
    for (size_t index = 0; index < points.size(); index += 1) {
        long long x = points[index].x;
        long long y = points[index].y;
        sum_x += x;
        sum_y += y;
        sum_xx += x * x;
        sum_xy += x * y;
    }
    long long numerator = count * sum_xy - sum_x * sum_y;
    long long denominator = count * sum_xx - sum_x * sum_x;
    if (denominator <= 0) {
        result.slope = 0;
    } else {
        result.slope = div_trunc(numerator * 1000, denominator);
    }
    if (result.slope > 0) {
        result.direction = "UP";
    } else if (result.slope < 0) {
        result.direction = "DOWN";
    } else {
        result.direction = "FLAT";
    }
    result.n = count;
    return true;
}

bool forecast(const Series &series, int steps, vector<Point> &rows) {
    vector<Point> points = sorted_points(series);
    if (points.empty()) {
        return false;
    }
    Trend trend;
    compute_trend(series, trend);
    const Point &last = points.back();
    for (int step = 1; step <= steps; step += 1) {
        Point point;
        point.x = last.x + step;
        point.y = last.y + div_trunc(trend.slope * step, 1000);
        rows.push_back(point);
    }
    return true;
}
