#include "app.h"

static int compare_sizes(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a == b) {
        return 0;
    }
    return a < b ? -1 : 1;
}

static int compare_dir_rows(const void *left, const void *right) {
    const DirRow *a = (const DirRow *)left;
    const DirRow *b = (const DirRow *)right;
    if (a->total != b->total) {
        return a->total > b->total ? -1 : 1;
    }
    return strcmp(a->folder, b->folder);
}

long long median_size(long long *sizes, int n) {
    if (n <= 0) {
        return 0;
    }
    qsort(sizes, (size_t)n, sizeof(long long), compare_sizes);
    if (n % 2 == 1) {
        return sizes[n / 2];
    }
    return (sizes[n / 2 - 1] + sizes[n / 2]) / 2;
}

int stats_line(const Store *store, char *out) {
    Entry rows[CAPACITY];
    int count = store_live(store, rows, CAPACITY);
    long long total = 0;
    long long maximum = 0;
    long long sizes[CAPACITY];
    char folders[CAPACITY][MAX_DIR_LEN + 1];
    int dirs = 0;
    for (int i = 0; i < count; ++i) {
        total += rows[i].size;
        sizes[i] = rows[i].size;
        if (rows[i].size > maximum) {
            maximum = rows[i].size;
        }
        bool known = false;
        for (int j = 0; j < dirs; ++j) {
            if (strcmp(folders[j], rows[i].folder) == 0) {
                known = true;
                break;
            }
        }
        if (!known && dirs < CAPACITY) {
            snprintf(folders[dirs], sizeof(folders[dirs]), "%s", rows[i].folder);
            dirs += 1;
        }
    }
    long long mean = 0;
    if (count > 0) {
        mean = total / count;
    }
    long long median = median_size(sizes, count);
    snprintf(out, LINE_MAX, "OK %lld %d %lld %lld %lld %d", total, count, maximum,
             mean, median, dirs);
    return 1;
}

int group_dirs(const Store *store, DirRow *out, int max_rows) {
    Entry rows[CAPACITY];
    int count = store_live(store, rows, CAPACITY);
    int dirs = 0;
    for (int i = 0; i < count; ++i) {
        int index = -1;
        for (int j = 0; j < dirs; ++j) {
            if (strcmp(out[j].folder, rows[i].folder) == 0) {
                index = j;
                break;
            }
        }
        if (index < 0) {
            if (dirs >= max_rows) {
                continue;
            }
            index = dirs;
            snprintf(out[index].folder, sizeof(out[index].folder), "%s", rows[i].folder);
            out[index].count = 0;
            out[index].total = 0;
            out[index].avg = 0;
            dirs += 1;
        }
        out[index].count += 1;
        out[index].total += rows[i].size;
    }
    for (int j = 0; j < dirs; ++j) {
        out[j].avg = out[j].count > 0 ? out[j].total / out[j].count : 0;
    }
    if (dirs > 1) {
        qsort(out, (size_t)dirs, sizeof(DirRow), compare_dir_rows);
    }
    return dirs;
}

int dirs_lines(const Store *store, char out[][LINE_MAX], int max_lines) {
    DirRow report[CAPACITY];
    int dirs = group_dirs(store, report, CAPACITY);
    if (max_lines < 1) {
        return 0;
    }
    snprintf(out[0], LINE_MAX, "OK %d", dirs);
    int lines = 1;
    for (int i = 0; i < dirs && lines < max_lines; ++i) {
        snprintf(out[lines], LINE_MAX, "%s %d %lld %lld", report[i].folder,
                 report[i].count, report[i].total, report[i].avg);
        lines += 1;
    }
    return lines;
}
