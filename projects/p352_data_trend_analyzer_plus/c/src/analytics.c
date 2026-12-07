#include "app.h"

long long div_trunc(long long a, long long b)
{
    if (b <= 0) {
        return 0;
    }
    if (a >= 0) {
        return a / b;
    }
    return -((-a) / b);
}

static int long_cmp(const void *left, const void *right)
{
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int compute_stats(const Series *sr, Stats *out)
{
    Point *pts = NULL;
    int n = series_sorted(sr, &pts);
    if (n == 0) {
        free(pts);
        return 0;
    }
    long long *values = (long long *)malloc((size_t)n * sizeof(long long));
    if (values == NULL) {
        free(pts);
        return 0;
    }
    long long total = 0;
    long long minimum = pts[0].y;
    long long maximum = pts[0].y;
    for (int i = 0; i < n; i += 1) {
        long long value = pts[i].y;
        values[i] = value;
        total += value;
        if (value < minimum) {
            minimum = value;
        }
        if (value > maximum) {
            maximum = value;
        }
    }
    qsort(values, (size_t)n, sizeof(long long), long_cmp);
    long long median = values[n / 2];
    if (n % 2 == 0) {
        median = div_trunc(values[n / 2 - 1] + values[n / 2], 2);
    }
    long long deviation = 0;
    for (int i = 0; i < n; i += 1) {
        long long value = values[i];
        deviation += value >= median ? value - median : median - value;
    }
    out->n = n;
    out->sum = total;
    out->min = minimum;
    out->max = maximum;
    out->mean = div_trunc(total, n);
    out->median = median;
    out->mad = div_trunc(deviation, n);
    free(values);
    free(pts);
    return 1;
}

int compute_trend(const Series *sr, Trend *out)
{
    Point *pts = NULL;
    int n = series_sorted(sr, &pts);
    if (n == 0) {
        free(pts);
        return 0;
    }
    long long sum_x = 0;
    long long sum_y = 0;
    long long sum_xx = 0;
    long long sum_xy = 0;
    for (int i = 0; i < n; i += 1) {
        long long x = pts[i].x;
        long long y = pts[i].y;
        sum_x += x;
        sum_y += y;
        sum_xx += x * x;
        sum_xy += x * y;
    }
    long long numerator = (long long)n * sum_xy - sum_x * sum_y;
    long long denominator = (long long)n * sum_xx - sum_x * sum_x;
    long long slope = 0;
    if (denominator > 0) {
        slope = div_trunc(numerator * INTEGER_BASE, denominator);
    }
    const char *direction = "FLAT";
    if (slope > 0) {
        direction = "UP";
    } else if (slope < 0) {
        direction = "DOWN";
    }
    out->n = n;
    out->slope = slope;
    out->dir = direction;
    free(pts);
    return 1;
}

int forecast(const Series *sr, int steps, Point *out)
{
    Point *pts = NULL;
    int n = series_sorted(sr, &pts);
    if (n == 0) {
        free(pts);
        return 0;
    }
    Trend trend;
    if (!compute_trend(sr, &trend)) {
        free(pts);
        return 0;
    }
    long long last_x = pts[n - 1].x;
    long long last_y = pts[n - 1].y;
    for (int step = 1; step <= steps; step += 1) {
        out[step - 1].x = (int)(last_x + step);
        out[step - 1].y = (int)(last_y + div_trunc(trend.slope * step, INTEGER_BASE));
    }
    free(pts);
    return steps;
}
