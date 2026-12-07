#include "app.h"

static int compare_severity(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int compare_day_id(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    if (a->day != b->day) {
        return a->day < b->day ? -1 : 1;
    }
    if (a->id != b->id) {
        return a->id < b->id ? -1 : 1;
    }
    return 0;
}

int severity_median_x100(const int *values, int count) {
    int ordered[MAX_RECORDS];
    if (count > MAX_RECORDS) {
        count = MAX_RECORDS;
    }
    for (int index = 0; index < count; index += 1) {
        ordered[index] = values[index];
    }
    qsort(ordered, (size_t)count, sizeof(int), compare_severity);
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return ordered[count / 2] * 100;
    }
    int left = ordered[count / 2 - 1];
    int right = ordered[count / 2];
    return (left + right) * 50;
}

void compute_stats(Store *store, const char *sym, char *out, int out_size) {
    Record rows[MAX_RECORDS];
    int count = store_matching(store, sym, rows, MAX_RECORDS);
    if (count == 0) {
        snprintf(out, (size_t)out_size, "STATS %s count=0", sym);
        return;
    }
    qsort(rows, (size_t)count, sizeof(Record), compare_day_id);
    int total_sev = 0;
    int total_dur = 0;
    int mild = 0;
    int moderate = 0;
    int severe = 0;
    for (int index = 0; index < count; index += 1) {
        total_sev += rows[index].severity;
        total_dur += rows[index].duration;
        if (rows[index].severity <= 3) {
            mild += 1;
        } else if (rows[index].severity <= 6) {
            moderate += 1;
        } else {
            severe += 1;
        }
    }
    int mean_x100 = (total_sev * 100) / count;
    int severities[MAX_RECORDS];
    for (int index = 0; index < count; index += 1) {
        severities[index] = rows[index].severity;
    }
    int median_x100 = severity_median_x100(severities, count);
    int mean_dur = total_dur / count;
    int min_sev = rows[0].severity;
    int max_sev = rows[0].severity;
    Record peak = rows[0];
    int above7 = 0;
    for (int index = 0; index < count; index += 1) {
        if (rows[index].severity < min_sev) {
            min_sev = rows[index].severity;
        }
        if (rows[index].severity > max_sev) {
            max_sev = rows[index].severity;
            peak = rows[index];
        }
        if (rows[index].severity >= 7) {
            above7 += 1;
        }
    }
    int delta = rows[count - 1].severity - rows[0].severity;
    int span = rows[count - 1].day - rows[0].day;
    snprintf(out, (size_t)out_size,
             "STATS %s count=%d mean_x100=%d median_x100=%d min=%d max=%d "
             "total_dur=%d mean_dur=%d first=%d last=%d delta=%d above7=%d "
             "mild=%d moderate=%d severe=%d peak=%d span=%d",
             sym, count, mean_x100, median_x100, min_sev, max_sev, total_dur,
             mean_dur, rows[0].day, rows[count - 1].day, delta, above7, mild,
             moderate, severe, peak.day, span);
}
