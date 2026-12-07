#include "common.h"

int64_t met_mean_score(const Territory *rows, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int index = 0; index < count; index++) {
        total += dom_score(&rows[index]);
    }
    return total / count;
}

static int compare_i64(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) {
        return -1;
    }
    return left > right ? 1 : 0;
}

int64_t met_median_potential(const Territory *rows, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t values[MAX_TERRITORIES];
    for (int index = 0; index < count; index++) {
        values[index] = rows[index].potential;
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    return values[(count - 1) / 2];
}

void met_render_filter(FILE *out, const Territory *rows, int count) {
    int64_t total = 0;
    fprintf(out, "RESULT %d\n", count);
    for (int index = 0; index < count; index++) {
        char line[LINE_CAP];
        dom_format(&rows[index], line, sizeof(line));
        fprintf(out, "%s\n", line);
        total += rows[index].potential;
    }
    fprintf(out, "SUMMARY %d mean_score=%" PRId64 " median_potential=%" PRId64
            " total_potential=%" PRId64 "\n",
            count, met_mean_score(rows, count), met_median_potential(rows, count), total);
}

typedef struct {
    char rep[17];
    int64_t actual;
    int64_t target;
    int64_t potential;
    int64_t count;
    int64_t score;
} LeaderRow;

static int g_metric;

static int64_t metric_value(const LeaderRow *row) {
    if (g_metric == 1) {
        return row->actual;
    }
    if (g_metric == 2) {
        return row->potential;
    }
    return row->score;
}

static int compare_leader(const void *left_ptr, const void *right_ptr) {
    const LeaderRow *left = (const LeaderRow *)left_ptr;
    const LeaderRow *right = (const LeaderRow *)right_ptr;
    int64_t left_value = metric_value(left);
    int64_t right_value = metric_value(right);
    if (left_value != right_value) {
        return left_value < right_value ? 1 : -1;
    }
    if (left->score != right->score) {
        return left->score < right->score ? 1 : -1;
    }
    return strcmp(left->rep, right->rep);
}

void met_leaderboard(FILE *out, const Territory *pool, int count,
                     int limit, int metric) {
    LeaderRow rows[MAX_REPS];
    int row_count = 0;
    for (int index = 0; index < count; index++) {
        int found = -1;
        for (int row = 0; row < row_count; row++) {
            if (strcmp(rows[row].rep, pool[index].rep_id) == 0) {
                found = row;
                break;
            }
        }
        if (found < 0) {
            found = row_count++;
            memset(&rows[found], 0, sizeof(rows[found]));
            snprintf(rows[found].rep, sizeof(rows[found].rep), "%s",
                     pool[index].rep_id);
        }
        rows[found].actual += pool[index].actual;
        rows[found].target += pool[index].target;
        rows[found].potential += pool[index].potential;
        rows[found].count++;
    }
    for (int row = 0; row < row_count; row++) {
        rows[row].score = rows[row].actual * 10000 / rows[row].target;
    }
    g_metric = metric;
    qsort(rows, (size_t)row_count, sizeof(LeaderRow), compare_leader);
    int shown = limit < row_count ? limit : row_count;
    fprintf(out, "LEADERBOARD %d\n", shown);
    for (int index = 0; index < shown; index++) {
        fprintf(out, "RANK %d %s %" PRId64 " %" PRId64 " %" PRId64 " %" PRId64
                " %" PRId64 "\n",
                index + 1, rows[index].rep, rows[index].score, rows[index].actual,
                rows[index].target, rows[index].potential, rows[index].count);
    }
}
