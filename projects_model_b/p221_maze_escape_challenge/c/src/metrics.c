#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

int64_t met_score_run(const Run *run) {
    int64_t row_distance = (int64_t)(run->height - 1) - run->pos_r;
    int64_t col_distance = (int64_t)(run->width - 1) - run->pos_c;
    int64_t progress;
    int64_t bonus = 0;
    int64_t raw;
    if (row_distance < 0) {
        row_distance = -row_distance;
    }
    if (col_distance < 0) {
        col_distance = -col_distance;
    }
    progress = 1200 - (row_distance + col_distance) * 35;
    if (progress < 0) {
        progress = 0;
    }
    if (strcmp(run->status, "ESCAPED") == 0) {
        bonus = 600;
    } else if (strcmp(run->status, "EXHAUSTED") == 0) {
        bonus = -250;
    }
    raw = 400 + (int64_t)run->level * 80 + progress + (int64_t)run->energy * 2 -
          (int64_t)run->traps * 30 + bonus;
    return raw > 0 ? raw : 0;
}

int64_t met_mean(const int64_t *values, int count) {
    int64_t total = 0;
    int index;
    if (count <= 0) {
        return 0;
    }
    for (index = 0; index < count; ++index) {
        total += values[index];
    }
    return total / count;
}

int64_t met_median(const int64_t *values, int count) {
    int64_t ordered[MAX_RUNS];
    int index;
    if (count <= 0) {
        return 0;
    }
    if (count > MAX_RUNS) {
        count = MAX_RUNS;
    }
    for (index = 0; index < count; ++index) {
        ordered[index] = values[index];
    }
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_i64);
    return ordered[(count - 1) / 2];
}

int64_t met_percentile(const int64_t *values, int count, int percent) {
    int64_t ordered[MAX_RUNS];
    int rank;
    int index;
    if (count <= 0) {
        return 0;
    }
    if (count > MAX_RUNS) {
        count = MAX_RUNS;
    }
    for (index = 0; index < count; ++index) {
        ordered[index] = values[index];
    }
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_i64);
    rank = (percent * count + 99) / 100 - 1;
    if (rank < 0) {
        rank = 0;
    }
    if (rank >= count) {
        rank = count - 1;
    }
    return ordered[rank];
}

int met_outliers(const int64_t *values, int count, int64_t median_steps) {
    int count_out = 0;
    int index;
    for (index = 0; index < count; ++index) {
        if (values[index] > median_steps * 2) {
            count_out += 1;
        }
    }
    return count_out;
}

void met_format_ranking(char *out, size_t cap, const Ranked *ranked, int count) {
    size_t used = 0;
    int index;
    if (count <= 0) {
        snprintf(out, cap, "none");
        return;
    }
    out[0] = '\0';
    for (index = 0; index < count; ++index) {
        const char *format = index == 0 ? "R%d:%" PRId64 : ",R%d:%" PRId64;
        int written;
        if (used >= cap) {
            break;
        }
        written = snprintf(out + used, cap - used, format, ranked[index].run->run_id,
                           ranked[index].value);
        if (written < 0) {
            break;
        }
        used += (size_t)written;
        if (used >= cap) {
            break;
        }
    }
}
