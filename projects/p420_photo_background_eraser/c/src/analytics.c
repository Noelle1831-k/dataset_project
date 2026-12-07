#include "app.h"

long long coverage_bp(long long foreground, long long total) {
    if (total <= 0) {
        return 0;
    }
    return (foreground * 10000) / total;
}

long long mean_row_milli(long long foreground, long long rows) {
    if (rows <= 0) {
        return 0;
    }
    return (foreground * 1000) / rows;
}

int median_of(int *values, int count) {
    int i = 0;
    if (count <= 0) {
        return 0;
    }
    for (i = 1; i < count; i += 1) {
        int key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = key;
    }
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

void stats_line(const Canvas *canvas, char *out, size_t cap) {
    int rows[APP_MAX_DIM];
    int row_count = 0;
    long long total = (long long)canvas_area(canvas);
    long long foreground = (long long)count_value(canvas, 1);
    long long background = total - foreground;
    row_count = row_counts(canvas, rows, APP_MAX_DIM);
    snprintf(out, cap, "STATS %lld %lld %lld %lld %lld %d",
             foreground,
             background,
             total,
             coverage_bp(foreground, total),
             mean_row_milli(foreground, (long long)row_count),
             median_of(rows, row_count));
}
